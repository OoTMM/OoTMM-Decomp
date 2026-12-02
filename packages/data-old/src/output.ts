/* Writing the build outputs (dist/) */
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'fs';
import { dirname, join } from 'path';

export const DIST_DIR = join(__dirname, '..', 'dist');

/*
 * Only rewrite files whose content changed: the native build recompiles
 * everything that includes a header whenever its timestamp changes.
 */
export function writeIfChanged(filename: string, content: string) {
  if (existsSync(filename) && readFileSync(filename, 'utf8') === content) {
    return;
  }
  mkdirSync(dirname(filename), { recursive: true });
  writeFileSync(filename, content);
}

/* Builds a C header, wrapped in an include guard */
export class CHeader {
  private lines: string[] = [];
  private guard: string;

  constructor(guard: string) {
    this.guard = guard;
  }

  define(name: string, value: number) {
    this.lines.push(`#define ${name} 0x${value.toString(16)}`);
  }

  toString() {
    return [`#ifndef ${this.guard}`, `#define ${this.guard}`, '', ...this.lines, '', '#endif', ''].join('\n');
  }
}
