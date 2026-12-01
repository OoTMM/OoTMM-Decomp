/* Converting extracted assets (textures, blobs, text) into includable C */
import { list, type NinjaWriter, type Paths, type Rule } from '../ninja.ts';

const N64TEXCONV: Rule = {
  name: 'n64texconv',
  command: '$tool $format "$u32" $in $out $palette',
  description: 'TEX $out',
};

/* PNG / JPEG -> .inc.c (OoT's n64texconv). CI formats also write a palette .inc.c */
export function n64texconv(n: NinjaWriter, args: { tool: string; out: string; src: string; format: string; u32?: boolean; palette?: string }) {
  n.build({
    rule: N64TEXCONV,
    outputs: args.out,
    implicitOutputs: args.palette,
    inputs: args.src,
    implicit: args.tool,
    vars: { tool: args.tool, format: args.format, u32: args.u32 ? 'u32' : '', palette: args.palette ?? '' },
  });
}

const BIN2C: Rule = {
  name: 'bin2c',
  command: '$tool -t 1 $in $out',
  description: 'BIN2C $out',
};

/* Binary blob -> .inc.c (OoT's bin2c) */
export function bin2c(n: NinjaWriter, args: { tool: string; out: string; src: string }) {
  n.build({ rule: BIN2C, outputs: args.out, inputs: args.src, implicit: args.tool, vars: { tool: args.tool } });
}

const ZAPD: Rule = {
  name: 'zapd',
  command: '$tool $mode -eh $args -i $in -o $out',
  description: 'ZAPD $out',
};

/* Texture / blob / JPEG -> .inc.c (MM's ZAPD: btex, bblb, bren) */
export function zapd(n: NinjaWriter, args: { tool: string; mode: 'btex' | 'bblb' | 'bren'; out: string; src: string; args?: string }) {
  n.build({ rule: ZAPD, outputs: args.out, inputs: args.src, implicit: args.tool, vars: { tool: args.tool, mode: args.mode, args: args.args ?? '' } });
}

const MSGENC: Rule = {
  name: 'msgenc',
  command: '${cross}gcc -E $cppflags $in | $python $tool $args --charmap $charmap - $out',
  description: 'MSGENC $out',
};

/* Message data header -> cpp -> encoded message header */
export function msgenc(n: NinjaWriter, args: { python: string; tool: string; out: string; src: string; cppflags: string[]; charmap: string; args: string; implicit?: Paths }) {
  n.build({
    rule: MSGENC,
    outputs: args.out,
    inputs: args.src,
    implicit: [...list(args.implicit), args.charmap, args.tool],
    vars: { cppflags: args.cppflags, python: args.python, tool: args.tool, args: args.args, charmap: args.charmap },
  });
}
