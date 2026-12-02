/*
 * The native game, built from native/ by this package's `build` script.
 *
 * TypeScript packages use the native build only through this module: the
 * base package, i.e. every file of the combo ROM, uncompressed, in one blob
 * (base.bin), described by a manifest (base.json). See native/tools/mkbase.py.
 */
import { promises as fs } from 'node:fs';
import path from 'node:path';

/* Where the native build writes its outputs */
export const DIST_DIR = path.resolve(__dirname, '..', 'dist');

export type BaseManifest = {
  /* Where the packer patches the `loader` file (byte offsets in that file) */
  loader: {
    /* GameConfig[] (ram, rom, size, entrypoint), in `games` order */
    gameConfigsOffset: number;
    /* FileConfig (file table ROM offset, entry count) */
    fileConfigOffset: number;
  };
  /* In GameConfig order */
  games: BaseGame[];
  /* Sorted by id */
  files: BaseFileEntry[];
};

export type BaseGame = {
  name: string;
  /* Name of the file loaded at `ram` to start the game */
  boot: string;
  ram: number;
  entrypoint: number;
};

export type BaseFileEntry = {
  /* e.g. "oot/ovl_En_Bom", "mm/dmadata", "loader" */
  name: string;
  id: number;
  /* Location in the blob. Identical files share their data */
  offset: number;
  size: number;
  /* Whether the packer should compress it */
  compress: boolean;
};

export type BaseFile = BaseFileEntry & {
  data: Uint8Array;
};

export type Base = {
  manifest: BaseManifest;
  /* In id order, with their contents */
  files: BaseFile[];
};

export async function loadBase(): Promise<Base> {
  const manifest: BaseManifest = JSON.parse(await fs.readFile(path.join(DIST_DIR, 'base.json'), 'utf8'));
  const blob = new Uint8Array(await fs.readFile(path.join(DIST_DIR, 'base.bin')));
  const files = manifest.files.map((entry) => ({ ...entry, data: blob.subarray(entry.offset, entry.offset + entry.size) }));
  return { manifest, files };
}
