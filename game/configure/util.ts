import fs from 'node:fs';
import path from 'node:path';
import { execFileSync } from 'node:child_process';

/* All paths handed to ninja are relative to the game directory, where ninja runs */
export const ROOT = path.resolve(import.meta.dirname, '..');
export const BUILD_DIR = 'build';
export const CROSS = 'mips64-ultra-elf-';

export const join = path.posix.join;

export function exists(rel: string) {
  return fs.existsSync(path.join(ROOT, rel));
}

/* Recursively list files under dir (relative to ROOT), sorted for deterministic output */
export function walk(dir: string, filter: (file: string) => boolean, skipDir?: (dir: string) => boolean): string[] {
  const out: string[] = [];
  const rec = (d: string) => {
    if (skipDir && skipDir(d)) {
      return;
    }
    const entries = fs.readdirSync(path.join(ROOT, d), { withFileTypes: true });
    entries.sort((a, b) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
    for (const entry of entries) {
      const rel = join(d, entry.name);
      if (entry.isDirectory()) {
        rec(rel);
      } else if (filter(rel)) {
        out.push(rel);
      }
    }
  };
  if (exists(dir)) {
    rec(dir);
  }
  return out;
}

/* Run the C preprocessor at configure time */
export function preprocess(args: string[]): string {
  return execFileSync(`${CROSS}gcc`, ['-E', ...args], { cwd: ROOT, encoding: 'utf8', maxBuffer: 64 * 1024 * 1024 });
}

/* Only rewrite when changed, so ninja doesn't see spurious changes */
export function writeIfChanged(rel: string, content: string) {
  const full = path.join(ROOT, rel);
  if (fs.existsSync(full) && fs.readFileSync(full, 'utf8') === content) {
    return;
  }
  fs.mkdirSync(path.dirname(full), { recursive: true });
  fs.writeFileSync(full, content);
}

export function hex(v: number) {
  return '0x' + v.toString(16).toUpperCase().padStart(8, '0');
}
