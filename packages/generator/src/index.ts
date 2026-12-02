import { promises as fs } from 'node:fs';
import path from 'node:path';

import { Monitor, options } from '@ootmm/core';

import { makeRandoFileSystem } from './file-system-builder';
import { buildRom } from './rom-builder';
import { generateSeed } from './seed';
import { applyLogic } from './randomize';

async function run() {
  const monitor = new Monitor({});
  const opts = options({ settings: { logic: 'none' } });
  const [logic, fileSystem] = await Promise.all([
    await generateSeed(monitor, opts),
    await makeRandoFileSystem(),
  ]);
  applyLogic(fileSystem, logic);
  const rom = await buildRom(fileSystem);
  const dir = path.resolve(__dirname, '..', '..', '..', 'out');
  await fs.mkdir(dir, { recursive: true });
  await fs.writeFile(path.resolve(dir, 'OoTMM.z64'), rom);
}

run().catch((err) => {
  console.error(err);
  process.exit(1);
});
