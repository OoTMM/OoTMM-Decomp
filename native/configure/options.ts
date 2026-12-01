/*
 * Command line options:
 *
 *   node configure.ts --data <dir> --dist <dir>
 *
 *   --data  @ootmm/data's generated JSON (input for the codegen)
 *   --dist  where to write the outputs consumed by the generator
 *
 * Paths are relative to native/. They are passed in rather than hardcoded so
 * that native/ doesn't need to know how the rest of the repository is laid out.
 */
import { parseArgs } from 'node:util';

const { values } = parseArgs({
  options: {
    data: { type: 'string' },
    dist: { type: 'string' },
  },
});

if (!values.data || !values.dist) {
  console.error('Usage: node configure.ts --data <dir> --dist <dir>');
  process.exit(1);
}

export const DATA_DIR: string = values.data;
export const DIST_DIR: string = values.dist;

/* To re-run configure with the same options */
export const CONFIGURE_ARGS = ['--data', DATA_DIR, '--dist', DIST_DIR];
