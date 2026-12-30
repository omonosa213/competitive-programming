"""Compare nine C++ programs with small brute-force oracles. Run from the repo root."""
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


def featured_cases(task):
    """Use small inputs where a direct simulation is affordable."""
    for _ in range(40):
        if task == "abc474_f":
            # For 3 <= n <= 5, indices n-1 and n have no larger multiples.
            # Raising both to t forces a[0] + 2*t - a[-2] - a[-1] <= t.
            n = rng.randint(3, 5)
            a = tuple(rng.randint(1, 8) for _ in range(n))
            upper = a[-2] + a[-1] - a[0]
            frontier = {a}
            answer = -1
            for steps in range(upper - a[0] + 1):
                if any(len(set(state)) == 1 for state in frontier):
                    answer = steps
                    break
                frontier = {tuple(x + (k % i == 0) for i, x in enumerate(state, 1))
                            for state in frontier for k in range(1, n + 1)}
            yield f"{n}\n" + " ".join(map(str, a)) + "\n", str(answer)
        elif task == "abc353_e":
            words = ["".join(rng.choices("abc", k=rng.randint(1, 8)))
                     for _ in range(rng.randint(2, 12))]
            total = 0
            for a, b in combinations(words, 2):
                for x, y in zip(a, b):
                    if x != y:
                        break
                    total += 1
            yield str(len(words)) + "\n" + "\n".join(words) + "\n", str(total)
        elif task == "dp_s":
            limit, d = rng.randint(1, 5000), rng.randint(1, 20)
            count = sum(sum(map(int, str(x))) % d == 0 for x in range(1, limit + 1))
            yield f"{limit}\n{d}\n", str(count)
        elif task == "abc222_f":
            n = rng.randint(2, 10)
            edges = [(rng.randrange(i), i, rng.randint(1, 12)) for i in range(1, n)]
            costs = [rng.randint(1, 30) for _ in range(n)]
            dist = [[0 if i == j else 10**6 for j in range(n)] for i in range(n)]
            lines = [str(n)]
            for a, b, w in edges:
                dist[a][b] = dist[b][a] = w
                lines.append(f"{a+1} {b+1} {w}")
            lines.append(" ".join(map(str, costs)))
            for k in range(n):
                for i in range(n):
                    for j in range(n):
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
            best = [max(dist[i][j] + costs[j] for j in range(n) if i != j)
                    for i in range(n)]
            yield "\n".join(lines) + "\n", "\n".join(map(str, best))


if __name__ == "__main__":
    with TemporaryDirectory() as tmp:
        basic = ("abc184_f", "abc247_e", "abc233_d", "1644", "1145")
        for task in basic + ("abc474_f", "abc353_e", "dp_s", "abc222_f"):
            src, = Path("solutions").rglob(task + "-*.cpp")
            exe = Path(tmp) / task
            run(["g++", "-std=gnu++17", "-O2", src, "-o", exe], check=True)
            generate = cases if task in basic else featured_cases
            for data, expected in generate(task):
                actual = run([exe], input=data, text=True, capture_output=True,
                             check=True, timeout=3).stdout.strip()
                if actual != expected:
                    raise AssertionError(f"{src}\n{data}Expected {expected}, got {actual}")
            print(f"{task} passed 40 cases")
