# Imports
import os
import subprocess
import sys

# Local imports
from repo_paths import SCRIPTS_DIR

# Ghidra's Script Manager runs these two, inside a Ghidra that is already up
MENU_SCRIPTS = {"create_data_label", "create_terminated_string"}

IMPORT_ALL = """
import importlib
import sys

failed = []
for name in sys.argv[1:]:
    try:
        importlib.import_module(name)
    except ImportError as error:
        failed.append(f"{name}: {error}")
sys.exit("\\n".join(failed) or 0)
"""


# Ghidra's classes can be imported only once a script has started the JVM. The
# other tests have stand-ins for them, so only a separate process shows a script
# that imports one, or a module that needs one, too early.
def test_no_script_needs_ghidra_before_it_starts_the_jvm():
    names = sorted(name[:-3] for name in os.listdir(SCRIPTS_DIR) if name.endswith(".py"))
    env = dict(os.environ, PYTHONPATH = SCRIPTS_DIR)
    result = subprocess.run([sys.executable, "-c", IMPORT_ALL, *(n for n in names if n not in MENU_SCRIPTS)],
                            env = env, capture_output = True, text = True, check = False)
    assert result.returncode == 0, result.stderr
