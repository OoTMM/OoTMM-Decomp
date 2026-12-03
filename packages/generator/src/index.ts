import { promises as fs } from 'node:fs';
import path from 'node:path';

import { makeSettings, Monitor, options } from '@ootmm/core';

import { makeRandoFileSystem } from './file-system-builder';
import { buildRom } from './rom-builder';
import { generateSeed } from './seed';
import { applyLogic } from './randomize';
import { makeSpoilerLog } from './spoiler';

async function run() {
  const monitor = new Monitor({});
  const settings = makeSettings({ logic: 'none' });
  const opts = options({ settings });
  const [logic, fileSystem] = await Promise.all([
    await generateSeed(monitor, opts),
    await makeRandoFileSystem(),
  ]);
  applyLogic(settings, fileSystem, logic);
  const spoiler = makeSpoilerLog(logic, opts);
  const rom = await buildRom(fileSystem);
  const dir = path.resolve(__dirname, '..', '..', '..', 'out');
  await fs.mkdir(dir, { recursive: true });
  await Promise.all([
    fs.writeFile(path.resolve(dir, 'OoTMM.z64'), rom),
    fs.writeFile(path.resolve(dir, 'OoTMM-Spoiler.txt'), spoiler),
  ]);
}

run().catch((err) => {
  console.error(err);
  process.exit(1);
});
