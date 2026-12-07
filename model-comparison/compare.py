import csv
from pathlib import Path


with Path(__file__).with_name("runs.csv").open(encoding="utf-8", newline="") as source:
    runs = {row["configuration"]: row for row in csv.DictReader(source)}

baseline = runs["codex"]
combined = runs["codex_with_deepseek"]
delta = int(combined["seconds"]) - int(baseline["seconds"])
percent = 100 * delta / int(baseline["seconds"])
print(f"Additional execution time: {delta} seconds ({percent:.1f}%)")
for name, row in runs.items():
    print(f"{name}: {row['checks_passed']}/{row['checks_total']} fixed checks passed")
