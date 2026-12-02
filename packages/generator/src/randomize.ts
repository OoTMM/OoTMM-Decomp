import { locationData, LogicResult } from '@ootmm/logic';
import { CHECKS_BY_LOCATION, RAW_GI } from '@ootmm/data';
import { RandoFileSystem } from './file-system';
import { sortBy } from 'lodash-es';
import { bufWriteU16BE, bufWriteU32BE } from './buffer';
import { padBuffer16 } from './util';

type Check = {
  key: number;
  gi: number;
  giCloak: number;
};

const GI = Object.fromEntries(RAW_GI.map((x, i) => ([x.name, { ...x, index: i + 1 }])));

function applyLogicChecks(fs: RandoFileSystem, logic: LogicResult) {
  /* Collect checks */
  let data: Check[] = [];
  for (const [loc, pi] of logic.items) {
    const locId = locationData(loc).id;
    const checkData = CHECKS_BY_LOCATION[locId];
    const gi = GI[pi.item.id];
    if (!gi) {
      throw new Error(`Unknown GI: ${pi.item.id}`);
    }
    const c: Check = { key: checkData.key, gi, giCloak: 0 };
    data.push(c);
  }

  /* Build the payload */
  data = sortBy(data, x => x.key);
  const buffer = new Uint8Array(data.length * 8);
  for (let i = 0; i < data.length; ++i) {
    const c = data[i];
    const base = i * 8;
    bufWriteU32BE(buffer, base + 0, c.key);
    bufWriteU16BE(buffer, base + 4, c.gi);
    bufWriteU16BE(buffer, base + 6, c.giCloak);
  }

  /* Inject the file */
  fs.addFile({
    id: 0x5,
    name: 'combo/checks',
    data: padBuffer16(buffer),
    compressed: false,
  });
}

export function applyLogic(fs: RandoFileSystem, logic: LogicResult) {
  applyLogicChecks(fs, logic);
}
