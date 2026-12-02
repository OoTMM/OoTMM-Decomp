"""
Parser for the (already preprocessed) decomp spec format:

    beginseg
        name "foo"
        address 0x80000000
        include "path/to/file.o"
    endseg
"""
from __future__ import annotations

import re
from dataclasses import dataclass, field


@dataclass
class Segment:
    name: str = ''
    # Raw statement lines, excluding beginseg/endseg, in order
    lines: list[str] = field(default_factory=list)

    @property
    def includes(self) -> list[str]:
        return [m.group(1) for line in self.lines if (m := re.fullmatch(r'include\s+"([^"]+)"', line))]

    def set_field(self, key: str, value: str) -> None:
        """Set (or replace) a single-valued statement such as `address`"""
        line = f'{key} {value}'
        for i, existing in enumerate(self.lines):
            if existing.split()[0] == key:
                self.lines[i] = line
                return
        # Right after the name, like the decomp specs do
        name_index = next(i for i, existing in enumerate(self.lines) if existing.startswith('name '))
        self.lines.insert(name_index + 1, line)


def parse_spec(text: str) -> list[Segment]:
    segments: list[Segment] = []
    current: Segment | None = None

    for raw in text.split('\n'):
        line = raw.strip()
        if not line:
            continue
        if line == 'beginseg':
            if current is not None:
                raise ValueError('spec: nested beginseg')
            current = Segment()
        elif line == 'endseg':
            if current is None:
                raise ValueError('spec: endseg without beginseg')
            segments.append(current)
            current = None
        elif current is not None:
            if m := re.fullmatch(r'name\s+"([^"]+)"', line):
                current.name = m.group(1)
            current.lines.append(line)
        else:
            raise ValueError(f'spec: statement outside of a segment: {line}')

    if current is not None:
        raise ValueError('spec: missing endseg')
    return segments


def serialize_spec(segments: list[Segment]) -> str:
    out: list[str] = []
    for seg in segments:
        out.append('beginseg')
        out.extend(f'    {line}' for line in seg.lines)
        out.append('endseg')
        out.append('')
    return '\n'.join(out)
