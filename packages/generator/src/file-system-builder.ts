import { promises as fs } from 'node:fs';
import path from 'node:path';

import { GAMES } from './config';
import { RandoFileSystem } from './file-system';

export class RandoFileSystemBuilder {
  async run() {
    const rfs = new RandoFileSystem();
    const dir = path.resolve(__dirname, '..', 'node_modules', '@ootmm', 'game', 'dist');
    let gameId = 0;
    for (const game of GAMES) {
      gameId++;
      const metadata = JSON.parse(await fs.readFile(path.join(dir, `${game}.json`), 'utf8'));
      const romBuffer = await fs.readFile(path.join(dir, `${game}.z64`));
      const rom = new Uint8Array(romBuffer.buffer, romBuffer.byteOffset, romBuffer.byteLength);
      const files = metadata.files;
      let fileId = 0;
      for (const f of files) {
        const name = `${game}/${f.name}`;
        const data = rom.slice(f.start, f.start + f.size);
        const id = (gameId << 24 | fileId) >>> 0;
        fileId++;
        rfs.addFile({ id, name, data, compressed: f.compressed, dma: { [game]: { start: f.start, size: f.size } } });
      }

      /* Metadata */
      rfs.meta.loaderOffsets.configs = metadata.loaderOffsets.configs;
      rfs.meta.loaderOffsets.file = metadata.loaderOffsets.file;
      rfs.meta.games[game].bootproc = metadata.game.bootproc;
      rfs.meta.games[game].ram = metadata.game.ram;
    }

    /* The loader & makerom are built once, separately from the games */
    for (const [id, name] of [[0, 'makerom'], [1, 'loader']] as const) {
      const buf = await fs.readFile(path.join(dir, `${name}.bin`));
      const data = new Uint8Array(buf.buffer, buf.byteOffset, buf.byteLength);
      rfs.addFile({ id, name, data, compressed: false, dma: {} });
    }

    /* Delete the old dmadata */
    rfs.deleteFile('oot/dmadata');
    rfs.deleteFile('mm/dmadata');

    return rfs;
  }
}

export async function makeRandoFileSystem() {
  const fsb = new RandoFileSystemBuilder();
  return fsb.run();
}
