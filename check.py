"""Compare five C++ programs with small brute-force oracles. Run from the repo root."""
from itertools import combinations
from pathlib import Path
from random import Random
from subprocess import run
from tempfile import TemporaryDirectory

rng = Random(213)


def cases(task):
    for _ in range(40):
        n = rng.randint(1, 10)
        a = [rng.randint(-5, 5) for _ in range(n)]
        header = str(n)
        if task == "abc184_f":
            a = [abs(x) + 1 for x in a]
            limit = rng.randint(1, 30)
            header += f" {limit}"
            sums = (sum(c) for k in range(n + 1) for c in combinations(a, k))
            expected = max(s for s in sums if s <= limit)
        elif task == "abc247_e":
            a = [abs(x) + 1 for x in a]
            lo, hi = sorted(rng.choices(range(1, 7), k=2))
            header += f" {hi} {lo}"
            expected = sum(min(b) == lo and max(b) == hi for b in intervals(a))
        elif task == "abc233_d":
            target = rng.randint(-6, 6)
            header += f" {target}"
            expected = sum(sum(b) == target for b in intervals(a))
        elif task == "1644":
            lo, hi = sorted(rng.choices(range(1, n + 1), k=2))
            header += f" {lo} {hi}"
            expected = max(sum(b) for b in intervals(a) if lo <= len(b) <= hi)
        elif task == "1145":
            a = [x + 6 for x in a]
            expected = max(k for k in range(1, n + 1) for c in combinations(a, k)
                           if all(x < y for x, y in zip(c, c[1:])))
        yield header + "\n" + " ".join(map(str, a)) + "\n", str(expected)


def intervals(a):
    return (a[i:j] for i in range(len(a)) for j in range(i + 1, len(a) + 1))


if __name__ == "__main__":
    with TemporaryDirectory() as tmp:
        for task in ("abc184_f", "abc247_e", "abc233_d", "1644", "1145"):
            src, = Path("solutions").rglob(task + "-*.cpp")
            exe = Path(tmp) / task
            run(["g++", "-std=gnu++17", "-O2", src, "-o", exe], check=True)
            for data, expected in cases(task):
                actual = run([exe], input=data, text=True, capture_output=True,
                             check=True, timeout=3).stdout.strip()
                if actual != expected:
                    raise AssertionError(f"{src}\n{data}Expected {expected}, got {actual}")
            print(f"{task} passed 40 cases")
