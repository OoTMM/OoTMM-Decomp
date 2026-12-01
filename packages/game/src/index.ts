/*
 * The native game, built from native/ by this package's `build` script.
 *
 * TypeScript packages use the native build only through this module.
 */
import path from 'node:path';

/* Where the native build writes its outputs */
export const DIST_DIR = path.resolve(__dirname, '..', 'dist');
