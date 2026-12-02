from __future__ import annotations

import os
import posixpath
import subprocess
from pathlib import Path
from typing import Callable

# All paths handed to ninja are relative to native/, where ninja runs
ROOT = Path(__file__).resolve().parent.parent
BUILD_DIR = 'build'
CROSS = 'mips64-ultra-elf-'

join = posixpath.join


def exists(rel: str) -> bool:
    return (ROOT / rel).exists()


def walk(directory: str, keep: Callable[[str], bool], skip_dir: Callable[[str], bool] | None = None) -> list[str]:
    """Recursively list files under a directory (relative to ROOT), sorted for deterministic output"""
    out: list[str] = []

    def rec(d: str) -> None:
        if skip_dir and skip_dir(d):
            return
        with os.scandir(ROOT / d) as it:
            entries = sorted(it, key=lambda e: e.name)
        for entry in entries:
            rel = join(d, entry.name)
            if entry.is_dir(follow_symlinks=False):
                rec(rel)
            elif keep(rel):
                out.append(rel)

    if exists(directory):
        rec(directory)
    return out


def preprocess(args: list[str]) -> str:
    """Run the C preprocessor at configure time"""
    return subprocess.run([f'{CROSS}gcc', '-E', *args], cwd=ROOT, check=True, capture_output=True, text=True).stdout


def write_if_changed(rel: str, content: str) -> None:
    """Only rewrite when changed, so ninja doesn't see spurious changes"""
    path = ROOT / rel
    if path.exists() and path.read_text() == content:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content)


def hex32(v: int) -> str:
    return f'0x{v:08X}'
