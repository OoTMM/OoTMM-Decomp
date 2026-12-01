/* Minimal ninja file writer */

export type Vars = Record<string, string | string[] | undefined>;
export type Paths = string | string[] | undefined;

export type BuildEdge = {
  outputs: Paths;
  rule: string;
  inputs?: Paths;
  implicit?: Paths;
  orderOnly?: Paths;
  implicitOutputs?: Paths;
  vars?: Vars;
};

export const list = (v: Paths): string[] => (v === undefined ? [] : Array.isArray(v) ? v : [v]);
const escapePath = (p: string) => p.replace(/\$/g, '$$$$').replace(/ /g, '$ ').replace(/:/g, '$:');

export class NinjaWriter {
  private lines: string[] = [];
  private outputs = new Set<string>();

  comment(text: string) {
    for (const line of text.split('\n')) {
      this.lines.push(`# ${line}`);
    }
  }

  newline() {
    this.lines.push('');
  }

  variable(name: string, value: string | string[], indent = 0) {
    this.lines.push(`${'  '.repeat(indent)}${name} = ${list(value).join(' ')}`);
  }

  rule(name: string, vars: Vars) {
    this.lines.push(`rule ${name}`);
    for (const [k, v] of Object.entries(vars)) {
      if (v !== undefined) {
        this.variable(k, v, 1);
      }
    }
    this.newline();
  }

  /* True if some edge already produces this path */
  has(output: string) {
    return this.outputs.has(output);
  }

  build(edge: BuildEdge) {
    for (const o of [...list(edge.outputs), ...list(edge.implicitOutputs)]) {
      if (this.outputs.has(o)) {
        throw new Error(`Duplicate build edge for ${o}`);
      }
      this.outputs.add(o);
    }
    let line = `build ${list(edge.outputs).map(escapePath).join(' ')}`;
    const implicitOutputs = list(edge.implicitOutputs);
    if (implicitOutputs.length) {
      line += ` | ${implicitOutputs.map(escapePath).join(' ')}`;
    }
    line += `: ${edge.rule}`;
    const inputs = list(edge.inputs);
    if (inputs.length) {
      line += ` ${inputs.map(escapePath).join(' ')}`;
    }
    const implicit = list(edge.implicit);
    if (implicit.length) {
      line += ` | ${implicit.map(escapePath).join(' ')}`;
    }
    const orderOnly = list(edge.orderOnly);
    if (orderOnly.length) {
      line += ` || ${orderOnly.map(escapePath).join(' ')}`;
    }
    this.lines.push(line);
    for (const [k, v] of Object.entries(edge.vars ?? {})) {
      if (v !== undefined) {
        this.variable(k, v, 1);
      }
    }
  }

  phony(name: string, inputs: Paths) {
    this.build({ outputs: name, rule: 'phony', inputs });
  }

  default(targets: Paths) {
    this.lines.push(`default ${list(targets).map(escapePath).join(' ')}`);
  }

  toString() {
    return this.lines.join('\n') + '\n';
  }
}
