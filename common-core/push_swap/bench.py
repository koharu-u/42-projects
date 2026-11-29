
#!/usr/bin/env python3

import argparse
import csv
import random
import statistics
import subprocess
import sys
import time
from collections import defaultdict
from pathlib import Path


STRATEGIES = ["simple", "medium", "complex"]
OPS = {
    "sa", "sb", "ss",
    "pa", "pb",
    "ra", "rb", "rr",
    "rra", "rrb", "rrr",
}


def make_random(n, seed):
    values = list(range(n))
    random.Random(seed).shuffle(values)
    return values


def make_reverse_shuffle(n, seed):
    values = list(range(n - 1, -1, -1))
    rng = random.Random(seed)

    # Swap approximately 10% of the elements.
    for _ in range(max(1, n // 10)):
        a = rng.randrange(n)
        b = rng.randrange(n)
        values[a], values[b] = values[b], values[a]

    return values


def make_sawtooth(n, seed):
    rng = random.Random(seed)
    period = rng.randint(3, min(31, n))
    return [i for offset in range(period) for i in range(offset, n, period)]


def make_zigzag(n, seed):
    rng = random.Random(seed)
    low = 0
    high = n - 1
    values = []
    take_low = bool(seed % 2)

    while low <= high:
        if take_low:
            values.append(low)
            low += 1
        else:
            values.append(high)
            high -= 1
        take_low = not take_low

    return values


def make_organ_pipe(n, seed):
    # Low -> high -> low
    midpoint = (n + 1) // 2
    values = list(range(midpoint)) + list(range(n - 1, midpoint - 1, -1))
    return values


def generate_cases(n, random_trials, mixed_trials, shape_trials):
    cases = []

    for seed in range(random_trials):
        cases.append(("random", seed, make_random(n, seed)))

    for seed in range(mixed_trials):
        cases.append((
            "reverse_shuffle",
            seed,
            make_reverse_shuffle(n, seed),
        ))

    for seed in range(shape_trials):
        cases.append(("sawtooth", seed, make_sawtooth(n, seed)))
        cases.append(("zigzag", seed, make_zigzag(n, seed)))
        cases.append(("organ_pipe", seed, make_organ_pipe(n, seed)))

    return cases


def apply_operation(a, b, op):
    if op == "sa":
        if len(a) >= 2:
            a[0], a[1] = a[1], a[0]
    elif op == "sb":
        if len(b) >= 2:
            b[0], b[1] = b[1], b[0]
    elif op == "ss":
        apply_operation(a, b, "sa")
        apply_operation(a, b, "sb")

    elif op == "pa":
        if b:
            a.insert(0, b.pop(0))
    elif op == "pb":
        if a:
            b.insert(0, a.pop(0))

    elif op == "ra":
        if a:
            a.append(a.pop(0))
    elif op == "rb":
        if b:
            b.append(b.pop(0))
    elif op == "rr":
        apply_operation(a, b, "ra")
        apply_operation(a, b, "rb")

    elif op == "rra":
        if a:
            a.insert(0, a.pop())
    elif op == "rrb":
        if b:
            b.insert(0, b.pop())
    elif op == "rrr":
        apply_operation(a, b, "rra")
        apply_operation(a, b, "rrb")


def validate_output(values, output):
    operations = output.splitlines()
    a = values.copy()
    b = []

    for op in operations:
        op = op.strip()

        if not op:
            continue

        if op not in OPS:
            return False, f"Unknown operation: {op}"

        apply_operation(a, b, op)

    if b:
        return False, f"Stack B is not empty ({len(b)} elements)"

    if a != sorted(values):
        return False, "Final stack is not sorted"

    return True, len(operations)


def run_strategy(binary, strategy, values, timeout):
    args = [
        str(binary),
        f"--{strategy}",
        *map(str, values),
    ]

    start = time.perf_counter()

    try:
        result = subprocess.run(
            args,
            capture_output=True,
            text=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired:
        return None, None, "Timeout"

    elapsed_ms = (time.perf_counter() - start) * 1000

    if result.returncode != 0:
        return None, elapsed_ms, (
            f"Exit code {result.returncode}: {result.stderr.strip()}"
        )

    valid, detail = validate_output(values, result.stdout)

    if not valid:
        return None, elapsed_ms, detail

    return detail, elapsed_ms, None


def main():
    parser = argparse.ArgumentParser(
        description="Stress benchmark for push_swap strategies"
    )

    parser.add_argument("--binary", default="./push_swap")
    parser.add_argument("--sizes", nargs="+", type=int,
                        default=[1000, 2000, 5000])
    parser.add_argument("--random-trials", type=int, default=100)
    parser.add_argument("--mixed-trials", type=int, default=50)
    parser.add_argument("--shape-trials", type=int, default=10)
    parser.add_argument("--timeout", type=float, default=30)
    parser.add_argument("--output", default="stress_results.csv")
    parser.add_argument("--strategies", nargs="+",
                        choices=STRATEGIES,
                        default=STRATEGIES)

    args = parser.parse_args()
    binary = Path(args.binary).resolve()

    if not binary.is_file():
        sys.exit(f"Binary not found: {binary}")

    rows = []
    totals = defaultdict(list)
    wins = defaultdict(int)
    errors = []

    for n in args.sizes:
        if n < 2:
            print(f"Skipping invalid size: {n}")
            continue

        cases = generate_cases(
            n,
            args.random_trials,
            args.mixed_trials,
            args.shape_trials,
        )

        print(f"\n{'=' * 65}")
        print(f"Testing n={n} | {len(cases)} inputs")
        print(f"{'=' * 65}")

        for index, (pattern, seed, values) in enumerate(cases, 1):
            case_results = {}

            for strategy in args.strategies:
                count, elapsed, error = run_strategy(
                    binary,
                    strategy,
                    values,
                    args.timeout,
                )

                if error:
                    errors.append((n, pattern, seed, strategy, error))
                    print(
                        f"[ERROR] n={n} {pattern} seed={seed} "
                        f"{strategy}: {error}"
                    )
                    continue

                case_results[strategy] = count
                totals[(n, pattern, strategy)].append(count)

                rows.append({
                    "n": n,
                    "pattern": pattern,
                    "seed": seed,
                    "strategy": strategy,
                    "operations": count,
                    "time_ms": round(elapsed, 3),
                })

            if "complex" in case_results and "medium" in case_results:
                if case_results["complex"] < case_results["medium"]:
                    wins[(n, pattern)] += 1

                    print(
                        f"[RADIX WINS] n={n} {pattern} seed={seed}: "
                        f"Radix={case_results['complex']} "
                        f"Medium={case_results['medium']} "
                        f"({case_results['medium'] - case_results['complex']} "
                        f"fewer ops)"
                    )

            if index % 25 == 0 or index == len(cases):
                print(f"Progress: {index}/{len(cases)}")

    # Save raw results.
    with open(args.output, "w", newline="") as file:
        writer = csv.DictWriter(
            file,
            fieldnames=[
                "n", "pattern", "seed",
                "strategy", "operations", "time_ms",
            ],
        )
        writer.writeheader()
        writer.writerows(rows)

    # Summary.
    print(f"\n{'=' * 80}")
    print("SUMMARY (operation counts)")
    print(f"{'=' * 80}")

    print(
        f"{'N':>6} {'Pattern':<18} {'Strategy':<10} "
        f"{'Min':>9} {'Median':>9} {'Mean':>9} {'Max':>9}"
    )

    for key, values in sorted(totals.items()):
        n, pattern, strategy = key

        print(
            f"{n:>6} {pattern:<18} {strategy:<10} "
            f"{min(values):>9} "
            f"{statistics.median(values):>9.1f} "
            f"{statistics.mean(values):>9.1f} "
            f"{max(values):>9}"
        )

    print(f"\n{'=' * 80}")
    print("RADIX vs MEDIUM")
    print(f"{'=' * 80}")

    for (n, pattern), count in sorted(wins.items()):
        print(
            f"n={n:<6} {pattern:<18} "
            f"Radix wins: {count} cases"
        )

    if not wins:
        print("No Radix wins found in this test set.")

    if errors:
        print(f"\nWARNING: {len(errors)} failed runs.")
        print("Check the errors above before trusting the results.")

    print(f"\nCSV saved to: {args.output}")


if __name__ == "__main__":
    main()
