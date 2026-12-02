"""Building tools that run on the host machine"""
from __future__ import annotations

from ..ninja import NinjaWriter, Paths, Rule

HOST_CC = Rule(
    name='host_cc',
    command='$host_cc -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
    description='HOSTCC $out',
    depfile='$out.d',
    deps='gcc',
)


def host_compile(n: NinjaWriter, *, out: str, src: str, flags: list[str]) -> None:
    """C source -> host object"""
    n.build(HOST_CC, out, inputs=src, variables={'cflags': flags})


HOST_LINK = Rule(
    name='host_link',
    command='$host_cc $in $ldflags -o $out',
    description='HOSTLD $out',
)


def host_link(n: NinjaWriter, *, out: str, objects: list[str], flags: list[str] | None = None) -> None:
    """Host objects -> executable"""
    n.build(HOST_LINK, out, inputs=objects, variables={'ldflags': flags or []})


# Delegates to the tool's own Makefile, which handles incremental builds.
# restat: when make has nothing to do, dependents aren't rebuilt.
MAKE_TOOL = Rule(
    name='make_tool',
    command='make -C $dir -j$$(nproc) $target',
    description='MAKE $out',
    restat=True,
)


def make_tool(n: NinjaWriter, *, out: str, directory: str, target: str, sources: Paths) -> None:
    """Build a tool with its own Makefile. Re-runs make whenever one of its sources changes"""
    n.build(MAKE_TOOL, out, implicit=sources, variables={'dir': directory, 'target': target})
