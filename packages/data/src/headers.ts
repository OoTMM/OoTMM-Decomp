/*
 * C headers generated from the data, for the native build (dist/include/).
 * Included as e.g. <combo/gi.h>.
 */
import { join } from 'path';
import { CHeader, DIST_DIR, writeIfChanged } from './output';

function emitHeader(name: string, header: CHeader) {
  writeIfChanged(join(DIST_DIR, 'include', name), header.toString());
}

/* Item IDs: GI_<id>, numbered from 1 in gi.yml order */
function giHeader(gi: { id: string }[]) {
  const header = new CHeader('GENERATED_GI_H');
  header.define('GI_NONE', 0);
  gi.forEach((item, i) => header.define(`GI_${item.id}`, i + 1));
  header.define('GI_MAX', gi.length + 1);
  return header;
}

export function emitHeaders(data: { gi: { id: string }[] }) {
  emitHeader('combo/gi.h', giHeader(data.gi));
}
