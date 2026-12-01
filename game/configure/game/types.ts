import type { NinjaWriter } from '../ninja.ts';

/* Python for the decomps' scripts (see requirements.txt) */
export const PYTHON = '.venv/bin/python3';

/* How a game converts textures / blobs / JPEGs into .inc.c files */
export type AssetConverter = {
  /* Returns the generated files */
  texture(n: NinjaWriter, args: { src: string; out: string; format: string; u32: boolean }): string[];
  blob(n: NinjaWriter, args: { src: string; out: string }): void;
  jpeg(n: NinjaWriter, args: { src: string; out: string }): void;
};

export type TextHeader = {
  /* Output, relative to the game's build dir */
  out: string;
  /* Source header, relative to the game's source dir */
  src: string;
  /* Extracted header it includes, relative to the extracted dir */
  extracted: string;
  /* Relative to the game's source dir */
  charmap: string;
  msgencArgs: string;
};

export type Game = {
  name: string;
  /* Decomp checkout, its extracted baserom, our build dir, its tools */
  src: string;
  extracted: string;
  out: string;
  tools: string;

  flags: {
    /* Preprocessing (spec, linker scripts, text, tables) */
    cpp: string[];
    /* C compilation */
    c: string[];
    /* Plain `as` */
    as: string[];
  };
  mmlVersion: string;

  /* Paths relative to the tools dir */
  mkldscript: string;
  msgenc: string;

  /* Linker scripts (relative to src) preprocessed and added to the final link */
  linkerScripts: string[];
  textHeaders: TextHeader[];
  assets: AssetConverter;

  /* Extra C flags for one object (see ObjectRef.rel) */
  objectFlags(rel: string): string[];
  /* Rules for this game's special objects, tried before the shared ones */
  objectRules: ObjectRule[];
  /* Extra generated headers every compile must wait for */
  generate?(n: NinjaWriter): string[];
};

/* An object file listed in the spec */
export type ObjectRef = {
  path: string;
  /* Path relative to the game's build dir, without `.o` (e.g. src/code/z_actor) */
  rel: string;
  /* All objects of the segment it belongs to */
  segment: string[];
};

/* Turns a spec object into build edges */
export type ObjectRule = {
  match(obj: ObjectRef): boolean;
  build(ctx: GameContext, obj: ObjectRef): void;
};

/* What object rules get to work with */
export type GameContext = {
  n: NinjaWriter;
  game: Game;
  /* Phony target for all generated headers; compiles wait on it */
  generated: string;
  /* Headers the audio tables include */
  audioTableHeaders: string[];
  /* Compile a C file with the game's flags + per-object flags */
  compile(out: string, src: string, extraFlags?: string[]): void;
  /* Same, then partial-link with data_with_rodata.ld (moves .data into .rodata) */
  compileDataToRodata(out: string, src: string, extraFlags?: string[], implicit?: string[]): void;
};
