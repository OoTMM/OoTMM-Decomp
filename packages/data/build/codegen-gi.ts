import { emit } from './helpers';

type Gi = {
  id: string;
  draw?: string;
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

function giSource(gi: Gi[]): string {
  return [
    '#include <combo/drawgi.h>',
    '',
    'const u8 kGetItemDrawID[] = {',
    ...gi.map((g) => `DRAWGI_${g.draw ?? 'NONE'},`),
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
