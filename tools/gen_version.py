#!/usr/bin/env python3
import subprocess
import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT_FILE = ROOT / "firmware" / "esp32" / "main" / "version_info.h"

def git_describe():
    try:
        return subprocess.check_output(
            ["git", "describe", "--tags", "--always"],
            cwd=ROOT
        ).decode().strip()
    except Exception:
        return "unknown"

def main():
    ver = git_describe()
    ts = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S UTC")

    content = f"""#pragma once

#define FW_VERSION_STR "{ver}"
#define FW_BUILD_TIME  "{ts}"
"""
    OUT_FILE.write_text(content)
    print(f"[+] Wrote {OUT_FILE}")

if __name__ == "__main__":
    main()
