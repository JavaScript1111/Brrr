#!/usr/bin/env python3
"""Summarize Buildroot's per-package instrumentation without extra tools."""
import collections
import sys


def summarize(path):
    starts = {}
    packages = collections.defaultdict(float)
    steps = collections.defaultdict(float)
    with open(path, encoding="utf-8") as log:
        for line in log:
            fields = line.strip().split(":", 3)
            if len(fields) != 4:
                continue
            timestamp, state, step, package = (field.strip() for field in fields)
            try:
                timestamp = float(timestamp)
            except ValueError:
                continue
            key = (package, step)
            if state == "start":
                starts[key] = timestamp
            elif state == "end" and key in starts:
                duration = max(0, timestamp - starts.pop(key))
                packages[package] += duration
                steps[step] += duration
    return packages, steps


def main():
    if len(sys.argv) != 2:
        raise SystemExit("usage: build-timings.py build-time.log")
    packages, steps = summarize(sys.argv[1])
    print("## Buildroot timing breakdown")
    print("\nPackage/step totals may overlap when work runs in parallel; "
          "they are not wall-clock time. Incomplete steps are omitted.\n")
    if not packages:
        print("No completed package steps recorded.")
        return
    print("### Slowest packages\n\n| Package | Seconds |\n|---|---:|")
    for package, duration in sorted(packages.items(), key=lambda item: -item[1])[:20]:
        print(f"| {package} | {duration:.1f} |")
    print("\n### Time by step\n\n| Step | Seconds |\n|---|---:|")
    for step, duration in sorted(steps.items(), key=lambda item: -item[1]):
        print(f"| {step} | {duration:.1f} |")


if __name__ == "__main__":
    main()
