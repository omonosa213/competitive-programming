"""AI-assisted differential tests for ABC341 E; run from the repository root."""
import random
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / "solutions/AtCoder/abc341/abc341_e-alternating-string.cpp"

def main():
    rng = random.Random(341)
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "solution"
        subprocess.run(["g++", "-std=gnu++17", "-O2", str(SOURCE), "-o", str(exe)], check=True)
        for _ in range(300):
            n = rng.randint(1, 50)
            q = rng.randint(1, 250)
            s = [rng.choice("01") for _ in range(n)]
            data = [f"{n} {q}", "".join(s)]
            expected = []
            for _ in range(q):
                left = rng.randrange(n)
                right = rng.randrange(left, n)
                t = rng.choice((1, 2))
                data.append(f"{t} {left + 1} {right + 1}")
                if t == 1:
                    for j in range(left, right + 1):
                        s[j] = "1" if s[j] == "0" else "0"
                else:
                    expected.append("Yes" if all(s[j] != s[j+1] for j in range(left, right)) else "No")
            result = subprocess.run([str(exe)], input="\n".join(data) + "\n",
                                    text=True, capture_output=True, check=True).stdout.split()
            assert result == expected, (data, result, expected)
    print("Passed 300 randomized differential cases with up to 250 range operations each.")

if __name__ == "__main__":
    main()
