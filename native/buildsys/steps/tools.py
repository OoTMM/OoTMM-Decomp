"""Other tools: file utilities, decomp build tools, and our own scripts"""
from __future__ import annotations

from ..ninja import NinjaWriter, Rule

COPY = Rule(
    name='copy',
    command='cp $in $out',
    description='COPY $out',
)


def copy(n: NinjaWriter, *, out: str, src: str) -> None:
    n.build(COPY, out, inputs=src)


# restat: when the content didn't change, the output keeps its timestamp and
# nothing that depends on it is rebuilt
COPY_IF_CHANGED = Rule(
    name='copy_if_changed',
    command='cmp -s $in $out || cp $in $out',
    description='SYNC $out',
    restat=True,
)


def copy_if_changed(n: NinjaWriter, *, out: str, src: str) -> None:
    """Copy a file, leaving the copy untouched when its content is the same"""
    n.build(COPY_IF_CHANGED, out, inputs=src)


SUBST_BUILD_DIR = Rule(
    name='subst_build_dir',
    command="sed -e 's|$$(BUILD_DIR)|$build_dir|g' $in > $out",
    description='GEN $out',
)


def subst_build_dir(n: NinjaWriter, *, out: str, src: str, build_dir: str) -> None:
    """Copy a file, replacing the decomp's $(BUILD_DIR) placeholder with our build dir"""
    n.build(SUBST_BUILD_DIR, out, inputs=src, variables={'build_dir': build_dir})


MKLDSCRIPT = Rule(
    name='mkldscript',
    command='$tool $in $out',
    description='MKLDSCRIPT $out',
)


def mkldscript(n: NinjaWriter, *, tool: str, out: str, spec: str) -> None:
    """Preprocessed spec -> linker script"""
    n.build(MKLDSCRIPT, out, inputs=spec, implicit=tool, variables={'tool': tool})


FADO = Rule(
    name='fado',
    command='$tool $in -n $overlay -o $out.s && ${cross}as $asflags $out.s -o $out',
    description='RELOC $out',
)


def fado(n: NinjaWriter, *, tool: str, out: str, overlay: str, objects: list[str], asflags: list[str]) -> None:
    """An overlay's objects -> its relocation table object"""
    n.build(FADO, out, inputs=objects, implicit=tool, variables={'tool': tool, 'overlay': overlay, 'asflags': asflags})


PYTHON_SCRIPT = Rule(
    name='python_script',
    command='$python $script -o $out $in',
    description='$desc $out',
)


def python_script(n: NinjaWriter, *, python: str, script: str, out: str, src: str, desc: str) -> None:
    """Run a decomp python script with the `script -o out in` convention"""
    n.build(PYTHON_SCRIPT, out, inputs=src, implicit=script, variables={'python': python, 'script': script, 'desc': desc})


MAKEYAR = Rule(
    name='makeyar',
    command='$python $script $in $out $symbols',
    description='YAR $out',
)


def makeyar(n: NinjaWriter, *, python: str, script: str, out: str, symbols: str, obj: str) -> None:
    """MM archives: object -> compressed archive + object holding the symbols of its files"""
    n.build(MAKEYAR, out, implicit_outputs=symbols, inputs=obj, implicit=script, variables={'python': python, 'script': script, 'symbols': symbols})


MKBASE = Rule(
    name='mkbase',
    command='$python -m tools.mkbase --makerom $makerom --loader $loader --game $games --blob $out --manifest $manifest',
    description='MKBASE $out',
)

MKBASE_SCRIPTS = ['tools/mkbase/__init__.py', 'tools/mkbase/__main__.py', 'tools/mkbase/elf.py', 'buildsys/spec.py']


def mkbase(n: NinjaWriter, *, python: str, blob: str, manifest: str, makerom: str, loader_elf: str, loader_bin: str, games: list[tuple[str, str, str]]) -> None:
    """Everything -> the base package consumed by the generator: blob + manifest (see tools/mkbase.py)"""
    n.build(
        MKBASE,
        blob,
        implicit_outputs=manifest,
        implicit=[makerom, loader_elf, loader_bin, *[path for _, elf, spec in games for path in (elf, spec)], *MKBASE_SCRIPTS],
        variables={
            'python': python,
            'makerom': makerom,
            'loader': [loader_elf, loader_bin],
            'games': ' --game '.join(' '.join(game) for game in games),
            'manifest': manifest,
        },
    )


CONFIGURE = Rule(
    name='configure',
    command='$python configure.py $configure_args',
    description='CONFIGURE',
    generator=True,
)


def regenerate(n: NinjaWriter, *, python: str, configure_args: list[str], implicit: list[str]) -> None:
    """Re-run configure.py when anything it read changes"""
    n.build(CONFIGURE, 'build.ninja', implicit=implicit, variables={'python': python, 'configure_args': configure_args})
