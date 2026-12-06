import { emit } from './helpers';

type Gi = {
  id: string;
  draw?: string;
  name?: string;
  add?: any;
};

type DrawGi = {
  id: string;
  func: string;
  object?: string;
  params?: string[];
};

const hex = (value: number) => `0x${value.toString(16)}`;

/* Item IDs: GI_<id>, numbered from 1 in gi.yml order */
function giHeader(gi: Gi[]): string {
  return [
    '#ifndef GENERATED_GI_H',
    '#define GENERATED_GI_H',
    '',
    '#define GI_NONE 0x00',
    '',
    ...gi.map((g, i) => `#define GI_${g.id} ${hex(i + 1)}`),
    `#define GI_MAX ${hex(gi.length + 1)}`,
    '',
    '#endif',
  ].join('\n');
}

const TEXT_TAGS: Record<string, string> = {
  '<C0>': 'TEXT_STR_SILVER',
  '<C1>': 'TEXT_STR_RED',
  '<C2>': 'TEXT_STR_PINK',
  '<C3>': 'TEXT_STR_YELLOW',
  '<C4>': 'TEXT_STR_BLUE',
  '<COLOR_BLUE>': 'TEXT_STR_BLUE',
};

function itemNameStr(name: string | undefined) {
  if (!name)
    return '""';

  const text = name.replace(/<\w+>/g, (tag) => {
    const macro = TEXT_TAGS[tag];
    if (!macro)
      throw new Error(`Unknown text tag ${tag} in item name: ${name}`);
    return `" ${macro} "`;
  });

  return `"${text}"`;
}

function giAddFunc(gi: Gi): string {
  let add = gi.add;
  if (!add) return 'ITEMADD_NONE';
  if (!Array.isArray(add))
    add = [add];
  return `ITEMADD_${add[0]}`;
}

function giAddParam(gi: Gi): string {
  let add = gi.add;
  if (!add) return '0';
  if (!Array.isArray(add))
    add = [add];
  const p = add[1];
  if (!p)
    return '0';
  return p.toString();
}

function giSource(gi: Gi[]): string {
  return [
    '#include <combo/drawgi.h>',
    '#include <combo/text.h>',
    '#include <combo/item.h>',
    '#include <combo/save.h>',
    '',
    'const u8 kGetItemDrawID[] = {',
    ...gi.map((g) => `DRAWGI_${g.draw ?? 'NONE'},`),
    '};',
    '',
    'const char* kGetItemNames[] = {',
    ...gi.map(g => `${itemNameStr(g.name)},`),
    '};',
    'const u8 kGetItemAddFuncIndices[] = {',
    ...gi.map(g => `${giAddFunc(g)},`),
    '};',
    'const u16 kGetItemAddFuncParams[] = {',
    ...gi.map(g => `${giAddParam(g)},`),
    '};',
  ].join('\n');
}

/* Draw IDs: DRAWGI_<id>, numbered from 0 in drawgi.yml order */
function drawGiHeader(drawGi: DrawGi[]): string {
  return [
    '#ifndef GENERATED_DRAWGI_H',
    '#define GENERATED_DRAWGI_H',
    '',
    '#define DRAWGI_NONE 0xff',
    '',
    ...drawGi.map((d, i) => `#define DRAWGI_${d.id} ${hex(i)}`),
    '',
    '#endif',
  ].join('\n');
}

function drawGiSource(drawGi: DrawGi[]): string {
  const uniqueParams = [...new Set(drawGi.flatMap((d) => d.params ?? []))].sort();

  return [
    '#include <z64.h>',
    '#include <combo/drawgi.h>',
    '',
    ...uniqueParams.map((p) => `extern u8 ${p}[];`),
    '',
    'const DrawGiEntry kDrawGiEntries[] = {',
    ...drawGi.map((d) => {
      const object = d.object ? `OBJECT_${d.object}` : '0';
      return `{ GetItem_Draw${d.func}, ${object}, { ${(d.params ?? []).join(', ')} } },`;
    }),
    '};',
  ].join('\n');
}

/* C headers and sources for the native build */
export async function emitGiCode(gi: Gi[], drawGi: DrawGi[]) {
  await Promise.all([
    emit('include/combo/gi_generated.h', giHeader(gi)),
    emit('src/z64/gi_generated.c', giSource(gi)),
    emit('include/combo/drawgi_generated.h', drawGiHeader(drawGi)),
    emit('src/z64/drawgi_generated.c', drawGiSource(drawGi)),
  ]);
}
