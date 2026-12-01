/*
 * Minimal ninja file writer.
 *
 * Rules are plain objects, declared in the file the first time an edge uses them,
 * so each build step can define its rule right next to the function that uses it.
 */

export type Paths = string | string[] | undefined;
export type Vars = Record<string, string | string[] | undefined>;

export type Rule = {
  name: string;
  command: string;
  description: string;
  depfile?: string;
  deps?: 'gcc';
  restat?: boolean;
  generator?: boolean;
};

export type Edge = {
  rule: Rule | 'phony';
  outputs: Paths;
  implicitOutputs?: Paths;
  inputs?: Paths;
  implicit?: Paths;
  orderOnly?: Paths;
  vars?: Vars;
};

export const list = (v: Paths): string[] => (v === undefined ? [] : Array.isArray(v) ? v : [v]);
const escapePath = (p: string) => p.replace(/\$/g, '$$$$').replace(/ /g, '$ ').replace(/:/g, '$:');
const escapePaths = (v: Paths) => list(v).map(escapePath).join(' ');

export class NinjaWriter {
  private lines: string[] = [];
  private outputs = new Set<string>();
  private rules = new Map<string, Rule>();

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

  /* True if some edge already produces this path */
  has(output: string) {
    return this.outputs.has(output);
  }

  build(edge: Edge) {
    const ruleName = edge.rule === 'phony' ? 'phony' : this.declareRule(edge.rule);

    for (const o of [...list(edge.outputs), ...list(edge.implicitOutputs)]) {
      if (this.outputs.has(o)) {
        throw new Error(`Duplicate build edge for ${o}`);
      }
      this.outputs.add(o);
    }

    let line = `build ${escapePaths(edge.outputs)}`;
    if (list(edge.implicitOutputs).length) {
      line += ` | ${escapePaths(edge.implicitOutputs)}`;
    }
    line += `: ${ruleName}`;
    if (list(edge.inputs).length) {
      line += ` ${escapePaths(edge.inputs)}`;
    }
    if (list(edge.implicit).length) {
      line += ` | ${escapePaths(edge.implicit)}`;
    }
    if (list(edge.orderOnly).length) {
      line += ` || ${escapePaths(edge.orderOnly)}`;
    }
    this.lines.push(line);

    for (const [k, v] of Object.entries(edge.vars ?? {})) {
      if (v !== undefined) {
        this.variable(k, v, 1);
      }
    }
  }

  phony(name: string, inputs: Paths) {
    this.build({ rule: 'phony', outputs: name, inputs });
  }

  default(targets: Paths) {
    this.lines.push(`default ${escapePaths(targets)}`);
  }

  toString() {
    return this.lines.join('\n') + '\n';
  }

  /* Write the rule block the first time a rule is used */
  private declareRule(rule: Rule) {
    const existing = this.rules.get(rule.name);
    if (existing) {
      if (existing !== rule) {
        throw new Error(`Two different rules are named ${rule.name}`);
      }
      return rule.name;
    }
    this.rules.set(rule.name, rule);

    this.lines.push(`rule ${rule.name}`);
    this.variable('command', rule.command, 1);
    this.variable('description', rule.description, 1);
    if (rule.depfile) this.variable('depfile', rule.depfile, 1);
    if (rule.deps) this.variable('deps', rule.deps, 1);
    if (rule.restat) this.variable('restat', '1', 1);
    if (rule.generator) this.variable('generator', '1', 1);
    this.newline();
    return rule.name;
  }
}
