/*
 * Parser for the (already preprocessed) decomp spec format:
 *
 *   beginseg
 *       name "foo"
 *       address 0x80000000
 *       include "path/to/file.o"
 *   endseg
 */

export type Segment = {
  name: string;
  /* Raw statement lines, excluding beginseg/endseg, in order */
  lines: string[];
};

export function parseSpec(text: string): Segment[] {
  const segments: Segment[] = [];
  let current: Segment | null = null;

  for (const raw of text.split('\n')) {
    const line = raw.trim();
    if (line === '') {
      continue;
    }
    if (line === 'beginseg') {
      if (current) {
        throw new Error('spec: nested beginseg');
      }
      current = { name: '', lines: [] };
    } else if (line === 'endseg') {
      if (!current) {
        throw new Error('spec: endseg without beginseg');
      }
      segments.push(current);
      current = null;
    } else if (current) {
      const m = line.match(/^name\s+"([^"]+)"$/);
      if (m) {
        current.name = m[1];
      }
      current.lines.push(line);
    } else {
      throw new Error(`spec: statement outside of a segment: ${line}`);
    }
  }

  if (current) {
    throw new Error('spec: missing endseg');
  }
  return segments;
}

export function segmentIncludes(seg: Segment): string[] {
  const out: string[] = [];
  for (const line of seg.lines) {
    const m = line.match(/^include\s+"([^"]+)"$/);
    if (m) {
      out.push(m[1]);
    }
  }
  return out;
}

/* Set (or replace) a single-valued statement such as `address` */
export function setSegmentField(seg: Segment, key: string, value: string) {
  const idx = seg.lines.findIndex((l) => l.split(/\s+/)[0] === key);
  const line = `${key} ${value}`;
  if (idx >= 0) {
    seg.lines[idx] = line;
  } else {
    /* Right after the name, like the decomp specs do */
    const nameIdx = seg.lines.findIndex((l) => l.startsWith('name '));
    seg.lines.splice(nameIdx + 1, 0, line);
  }
}

export function serializeSpec(segments: Segment[]): string {
  const out: string[] = [];
  for (const seg of segments) {
    out.push('beginseg');
    for (const line of seg.lines) {
      out.push(`    ${line}`);
    }
    out.push('endseg');
    out.push('');
  }
  return out.join('\n');
}
