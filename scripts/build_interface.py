from pathlib import Path
from subprocess import check_call

Import("env")

# The OTA image serves the compressed header, so rebuilding dist alone is insufficient.
if not BUILD_TARGETS or "upload" in BUILD_TARGETS:
    root = Path(env.subst("$PROJECT_DIR"))
    for directory in (root / "interface", root):
        if not (directory / "node_modules").is_dir():
            check_call(["npm", "ci"], cwd=directory)
        check_call(["npm", "run", "build"], cwd=directory)
