"""Compare bof à Git sur les fichiers de tests.

Usage: python3 tests/run.py ./bof [ETAPE]

Chaque fichier tests/etapeN_*.sh est un script de quelques commandes. Il est
lancé deux fois par sh, chaque fois dans une copie neuve du répertoire
tests/data. La première fois, la commande bof est votre programme. La seconde
fois, c'est tests/bof-git, un script qui traduit chaque commande de bof en
commandes de Git. Les sorties standard et les codes de retour doivent être
identiques. Quand un fichier .attendu accompagne le test, la sortie de votre
programme est comparée à ce fichier et non à celle de Git.

Les commandes git d'un script lisent et écrivent leurs objets dans
.bof/objects, le magasin de bof. Un objet écrit par bof est donc relu par Git
et un objet écrit par Git est relu par bof.
"""
import glob
import os
import shutil
import subprocess
import sys

TIMEOUT = 20  # secondes

here = os.path.dirname(os.path.abspath(__file__))
program = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(here, "..", "bof")
last = int(sys.argv[2]) if len(sys.argv) > 2 else 6
reference = os.path.join(here, "bof-git")
tmp = os.path.join(here, "tmp")
if not os.access(program, os.X_OK):
    sys.exit(f"{program} n'existe pas ou n'est pas exécutable. Lancez make d'abord.")
if shutil.which("git") is None:
    sys.exit("La commande git est introuvable et les tests en ont besoin.")


def run(bof, script, name):
    """Lance script avec sh dans une copie neuve de data, où bof est la commande bof."""
    root = os.path.join(tmp, name)
    shutil.rmtree(root, ignore_errors=True)
    work, home, bindir, repo = (os.path.join(root, d) for d in ("data", "home", "bin", "depot"))
    shutil.copytree(os.path.join(here, "data"), work)
    os.makedirs(home)
    os.makedirs(bindir)
    os.symlink(bof, os.path.join(bindir, "bof"))

    # Les réglages Git de la machine et un dépôt englobant sont écartés.
    env = {k: v for k, v in os.environ.items() if not k.startswith("GIT_")}
    env.update(HOME=home, XDG_CONFIG_HOME=os.path.join(home, ".config"), GIT_CONFIG_NOSYSTEM="1",
               LC_ALL="C", PATH=bindir + os.pathsep + os.environ.get("PATH", ""))
    subprocess.run(["git", "init", "-q", repo], env=env, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    gitdir = os.path.join(repo, ".git")
    with open(os.path.join(gitdir, "config"), "a") as f:
        f.write("[core]\n\tquotePath = false\n\tautocrlf = false\n")
    with open(os.path.join(gitdir, "info", "exclude"), "a") as f:
        f.write(".bof/\n")
    env.update(GIT_DIR=gitdir, GIT_WORK_TREE=work,
               GIT_OBJECT_DIRECTORY=os.path.join(work, ".bof", "objects"))
    try:
        r = subprocess.run(["sh", script], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.PIPE, cwd=work, env=env, timeout=TIMEOUT)
        return r.stdout.decode(errors="replace"), r.returncode, r.stderr.decode(errors="replace")
    except subprocess.TimeoutExpired:
        return None, None, ""


failed = False
for step in range(1, last + 1):
    scripts = sorted(glob.glob(os.path.join(here, f"etape{step}_*.sh")))
    passed = 0
    for script in scripts:
        name = os.path.basename(script)[:-3]
        out, code, err = run(program, script, "bof")
        expected_file = script[:-3] + ".attendu"
        if os.path.exists(expected_file):
            ref_out, ref_code = open(expected_file).read(), 0
        else:
            ref_out, ref_code, _ = run(reference, script, "git")
        if out == ref_out and code == ref_code:
            passed += 1
            continue
        failed = True
        print(f"  ÉCHEC {name}")
        if out is None:
            print(f"    le script ne rend pas la main après {TIMEOUT} s")
            continue
        if out != ref_out:
            print("    sortie attendue :")
            for line in (ref_out or "").splitlines()[:12]:
                print(f"      {line}")
            print("    sortie obtenue :")
            for line in out.splitlines()[:12]:
                print(f"      {line}")
        if code != ref_code:
            print(f"    code de retour attendu {ref_code}, obtenu {code}")
        if err.strip():
            print("    sortie d'erreur :")
            for line in err.splitlines()[:6]:
                print(f"      {line}")
    print(f"étape {step} : {passed}/{len(scripts)}")
shutil.rmtree(tmp, ignore_errors=True)
sys.exit(1 if failed else 0)
