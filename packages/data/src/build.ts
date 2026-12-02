import { readFileSync } from 'fs';
import { join } from 'path';
import { parse as parseYaml } from 'yaml';
import * as CSV from 'csv/sync';

import { DIST_DIR, writeIfChanged } from './output';
import { emitHeaders } from './headers';

function emitRaw(filename: string, data: string) {
  writeIfChanged(join(DIST_DIR, filename), data);
}

function emit(filename: string, data: any) {
  emitRaw(`data/${filename}.json`, JSON.stringify(data))
}

function loadYaml(name: string): any {
  const file = readFileSync(join(__dirname, name), 'utf8');
  return parseYaml(file);
}

function loadTxt(name: string): string {
  return readFileSync(join(__dirname, name), 'utf8');
}

function loadCsv(name: string): any[] {
  const content = readFileSync(join(__dirname, name), "utf8");
  return CSV.parse(content, { columns: true, skip_empty_lines: true, trim: true });
}

const DATA_WORLD = {
  oot: {
    overworld: loadYaml('world/oot/overworld.yml'),
    boss: loadYaml('world/oot/boss.yml'),
    DT: loadYaml('world/oot/deku_tree.yml'),
    DC: loadYaml('world/oot/dodongo_cavern.yml'),
    JJ: loadYaml('world/oot/jabu_jabu.yml'),
    Forest: loadYaml('world/oot/forest_temple.yml'),
    Fire: loadYaml('world/oot/fire_temple.yml'),
    Water: loadYaml('world/oot/water_temple.yml'),
    Spirit: loadYaml('world/oot/spirit_temple.yml'),
    Shadow: loadYaml('world/oot/shadow_temple.yml'),
    BotW: loadYaml('world/oot/bottom_of_the_well.yml'),
    IC: loadYaml('world/oot/ice_cavern.yml'),
    Gerudo: loadYaml('world/oot/gerudo_fortress.yml'),
    GTG: loadYaml('world/oot/gerudo_training_grounds.yml'),
    Ganon: loadYaml('world/oot/ganon_castle.yml'),
    Ganon2: loadYaml('world/oot/ganon_tower.yml'),
    TCG: loadYaml('world/oot/treasure_chest_game.yml'),
  },
  mq: {
    DT: loadYaml('world/mq/deku_tree_mq.yml'),
    DC: loadYaml('world/mq/dodongo_cavern_mq.yml'),
    JJ: loadYaml('world/mq/jabu_jabu_mq.yml'),
    Forest: loadYaml('world/mq/forest_temple_mq.yml'),
    Fire: loadYaml('world/mq/fire_temple_mq.yml'),
    Water: loadYaml('world/mq/water_temple_mq.yml'),
    Spirit: loadYaml('world/mq/spirit_temple_mq.yml'),
    Shadow: loadYaml('world/mq/shadow_temple_mq.yml'),
    BotW: loadYaml('world/mq/bottom_of_the_well_mq.yml'),
    IC: loadYaml('world/mq/ice_cavern_mq.yml'),
    GTG: loadYaml('world/mq/gerudo_training_grounds_mq.yml'),
    Ganon: loadYaml('world/mq/ganon_castle_mq.yml'),
  },
  mm: {
    overworld: loadYaml('world/mm/overworld.yml'),
    WF: loadYaml('world/mm/woodfall_temple.yml'),
    SH: loadYaml('world/mm/snowhead_temple.yml'),
    GB: loadYaml('world/mm/great_bay_temple.yml'),
    ST: loadYaml('world/mm/stone_tower_temple.yml'),
    IST: loadYaml('world/mm/stone_tower_temple_inverted.yml'),
    PF: loadYaml('world/mm/pirate_fortress.yml'),
    ACoI: loadYaml('world/mm/ancient_castle_of_ikana.yml'),
    BtW: loadYaml('world/mm/beneath_the_well.yml'),
    SS: loadYaml('world/mm/secret_shrine.yml'),
    SSH: loadYaml('world/mm/swamp_spider_house.yml'),
    OSH: loadYaml('world/mm/ocean_spider_house.yml'),
    Moon: loadYaml('world/mm/moon.yml'),
    DekuPalace: {},
  },
  mm_us: {
    DekuPalace: loadYaml('world/mm_us/overworld_deku_palace_us.yml'),
  },
  mm_jp: {
    DekuPalace: loadYaml('world/mm_jp/overworld_deku_palace_jp.yml'),
  },
};

const DATA_FILES = {
  oot: loadTxt('files/files-oot.txt').trim().split('\n'),
  mm: loadTxt('files/files-mm.txt').trim().split('\n'),
};

const MACROS = {
  common: loadYaml('macros/macros_common.yml'),
  oot: loadYaml('macros/macros_oot.yml'),
  mm: loadYaml('macros/macros_mm.yml'),
};

const POOL = {
  oot: loadCsv('pool/pool_oot.csv'),
  mm: loadCsv('pool/pool_mm.csv'),
};

const HINTS_DATA = {
  oot: loadCsv('hints/hints_oot.csv'),
  mm: loadCsv('hints/hints_mm.csv'),
};

emit('data-world', DATA_WORLD);
emit('data-scenes', loadYaml('defs/scenes.yml'));
emit('data-npc', loadYaml('defs/npc.yml'));
emit('data-regions', loadYaml('defs/regions.yml'));
emit('data-hints', loadYaml('defs/hints.yml'));
emit('data-entrances', loadYaml('defs/entrances.yml'));
const GI = loadYaml('defs/gi.yml');
const DrawGI = loadYaml('defs/drawgi.yml');
emit('data-gi', GI);
emit('data-drawgi', DrawGI);
emit('data-files', DATA_FILES);
emit('data-macros', MACROS);
emit('data-pool', POOL);
emit('data-hints-raw', HINTS_DATA);

function buildGiHeader() {
  const src: string[] = [];
  src.push('#ifndef GENERATED_GI_H');
  src.push('#define GENERATED_GI_H');
  src.push('');
  src.push('#define GI_NONE 0x00');
  src.push('');
  for (let i in GI) {
    const gi = GI[i];
    src.push(`#define GI_${gi.id} 0x${(Number(i) + 1).toString(16)}`);
  }
  src.push(`#define GI_MAX 0x${(GI.length + 1).toString(16)}`)
  src.push('');
  src.push('#endif');
  emitRaw('include/combo/gi_generated.h', src.join('\n'));
}

function buildGiSource() {
  const src: string[] = [];
  src.push('#include <z64.h>');
  src.push('#include <combo/drawgi.h>')
  src.push('');
  src.push('const u16 kGetItemObjects[] = {');
  for (const g of GI) {
    let objTxt = '0';
    const obj = g.object;
    if (obj) {
      objTxt = `OBJECT_${obj}`;
    }
    src.push(`${objTxt},`)
  }
  src.push('};')
  src.push('');
  src.push('const u8 kGetItemDrawID[] = {');
  for (const g of GI) {
    const draw = g.draw ?? 'NONE';
    src.push(`DRAWGI_${draw},`);
  }
  src.push('};');
  emitRaw('src/z64/gi_generated.c', src.join('\n'));
}

function buildDrawGiHeader() {
  const hDrawGi: string[] = [];
  hDrawGi.push('#ifndef GENERATED_DRAWGI_H');
  hDrawGi.push('#define GENERATED_DRAWGI_H');
  hDrawGi.push('');
  hDrawGi.push('#define DRAWGI_NONE 0xff');
  hDrawGi.push('');
  for (let i in DrawGI) {
    const dgi = DrawGI[i];
    hDrawGi.push(`#define DRAWGI_${dgi.id} 0x${Number(i).toString(16)}`);
  }
  hDrawGi.push('');
  hDrawGi.push('#endif');
  emitRaw('include/combo/drawgi_generated.h', hDrawGi.join('\n'));
}

function buildDrawGiSource() {
  const src: string[] = [];
  const uniqueParams: string[] = [...new Set((DrawGI as any[]).map(x => (x.params || [])).flat())].sort();

  src.push('#include <combo/drawgi.h>')
  src.push('');
  for (const p of uniqueParams) {
    src.push(`extern u8 ${uniqueParams}[];`);
  }
  src.push('');
  src.push('const DrawGiEntry kDrawGiEntries[] = {');
  for (const g of DrawGI) {
    src.push(`GetItem_Draw${g.func}, { ${(g.params || []).join(', ')} },`);
  }
  src.push('};')
  emitRaw('src/z64/drawgi_generated.c', src.join('\n'));
}

function buildGI() {
  buildGiHeader();
  buildGiSource();
  buildDrawGiHeader();
  buildDrawGiSource();
}

buildGI()
