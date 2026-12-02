import { loadBase } from '@ootmm/game';

import { RandoFileSystem } from './file-system';

/* The files of the base package, ready to be modified and packed */
export async function makeRandoFileSystem() {
  const base = await loadBase();
  const rfs = new RandoFileSystem({ loader: base.manifest.loader, games: base.manifest.games });
  for (const f of base.files) {
    rfs.addFile({ id: f.id, name: f.name, data: f.data, compressed: f.compress });
  }
  return rfs;
}
