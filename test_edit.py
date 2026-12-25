"""Check reproducibility of the edit and sample animation on either side of each cut."""
from pathlib import Path
import subprocess
import shutil
import tempfile
import sys

root = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as scratch:
    tmp = Path(scratch)
    for name in ('morph.txt', 'words.txt', 'score.txt', 'camera.txt', 'lyrics.txt', '123.lrc'):
        shutil.copy(root / name, tmp / name)

    def run(*cmd):
        return subprocess.run(cmd, cwd=tmp, check=True, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE).stdout

    run(sys.executable, root / 'timing.py')
    run(sys.executable, root / 'validate.py')
    for name in ('123.lrc', 'lyrics.txt'):
        assert (root / name).read_bytes() == (tmp / name).read_bytes(), name
    shutil.copytree(root / 'fonts', tmp / 'fonts')
    run(sys.executable, root / 'asset.py')
    run('g++', '-std=c++17', '-DWW=320', '-O2', '-fopenmp',
        root / 'film.cpp', '-o', tmp / 'film')
    cuts = [float(line.split()[0]) for line in (tmp / 'morph.txt').read_text().splitlines()]
    times = [max(0, round(t*60)-1) for t in cuts[:-1]]
    times += [round(t*60) for t in (1.08, 68.12, 120.65, 122.62, 155.28, 184.35, 204.5)]
    size = 320 * 180 * 3
    for f in times:
        seq = run('./film', '60', str(f), str(f+2), '1')
        assert len(seq) == 2*size and seq[:size] != seq[size:], f
        assert run('./film', '60', str(f+1), str(f+2), '1') == seq[size:], f
    print(len(times), 'pairs passed, including isolated frame reproduction')
