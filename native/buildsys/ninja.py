"""
Minimal ninja file writer.

Rules are plain objects, declared in the file the first time an edge uses them,
so each build step can define its rule right next to the function that uses it.
"""
from __future__ import annotations

from dataclasses import dataclass

# A path, a list of paths, or nothing
Paths = str | list[str] | None
# Edge variables: a string, a list joined with spaces, or nothing (omitted)
Vars = dict[str, str | list[str] | None]


@dataclass(frozen=True)
class Rule:
    name: str
    command: str
    description: str
    depfile: str | None = None
    deps: str | None = None
    restat: bool = False
    generator: bool = False


def as_list(v: Paths) -> list[str]:
    if v is None:
        return []
    if isinstance(v, str):
        return [v]
    return v


def _escape_path(p: str) -> str:
    return p.replace('$', '$$').replace(' ', '$ ').replace(':', '$:')


def _escape_paths(v: Paths) -> str:
    return ' '.join(_escape_path(p) for p in as_list(v))


class NinjaWriter:
    def __init__(self) -> None:
        self._lines: list[str] = []
        self._outputs: set[str] = set()
        self._rules: dict[str, Rule] = {}

    def comment(self, text: str) -> None:
        for line in text.split('\n'):
            self._lines.append(f'# {line}')

    def newline(self) -> None:
        self._lines.append('')

    def variable(self, name: str, value: str | list[str], indent: int = 0) -> None:
        self._lines.append(f"{'  ' * indent}{name} = {' '.join(as_list(value))}")

    def has(self, output: str) -> bool:
        """True if some edge already produces this path"""
        return output in self._outputs

    def build(
        self,
        rule: Rule | str,
        outputs: Paths,
        *,
        implicit_outputs: Paths = None,
        inputs: Paths = None,
        implicit: Paths = None,
        order_only: Paths = None,
        variables: Vars | None = None,
    ) -> None:
        """rule is a Rule, or 'phony'"""
        rule_name = rule if isinstance(rule, str) else self._declare_rule(rule)

        for o in as_list(outputs) + as_list(implicit_outputs):
            if o in self._outputs:
                raise ValueError(f'Duplicate build edge for {o}')
            self._outputs.add(o)

        line = f'build {_escape_paths(outputs)}'
        if as_list(implicit_outputs):
            line += f' | {_escape_paths(implicit_outputs)}'
        line += f': {rule_name}'
        if as_list(inputs):
            line += f' {_escape_paths(inputs)}'
        if as_list(implicit):
            line += f' | {_escape_paths(implicit)}'
        if as_list(order_only):
            line += f' || {_escape_paths(order_only)}'
        self._lines.append(line)

        for k, v in (variables or {}).items():
            if v is not None:
                self.variable(k, v, 1)

    def phony(self, name: str, inputs: Paths) -> None:
        self.build('phony', name, inputs=inputs)

    def default(self, targets: Paths) -> None:
        self._lines.append(f'default {_escape_paths(targets)}')

    def __str__(self) -> str:
        return '\n'.join(self._lines) + '\n'

    def _declare_rule(self, rule: Rule) -> str:
        """Write the rule block the first time a rule is used"""
        existing = self._rules.get(rule.name)
        if existing is not None:
            if existing is not rule:
                raise ValueError(f'Two different rules are named {rule.name}')
            return rule.name
        self._rules[rule.name] = rule

        self._lines.append(f'rule {rule.name}')
        self.variable('command', rule.command, 1)
        self.variable('description', rule.description, 1)
        if rule.depfile:
            self.variable('depfile', rule.depfile, 1)
        if rule.deps:
            self.variable('deps', rule.deps, 1)
        if rule.restat:
            self.variable('restat', '1', 1)
        if rule.generator:
            self.variable('generator', '1', 1)
        self.newline()
        return rule.name
