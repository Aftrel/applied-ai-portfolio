import csv
from pathlib import Path


with Path(__file__).with_name("best-by-speed.csv").open(encoding="utf-8", newline="") as source:
    rows = list(csv.DictReader(source))

ranking = sorted(rows, key=lambda row: float(row["damage"]), reverse=True)
winner = float(ranking[0]["damage"])
print(f"{len(ranking)} speed values")
for row in ranking[:5]:
    damage = float(row["damage"])
    gap = 100 * (winner - damage) / winner
    print(f"Speed {row['speed']}: {damage:,.0f} damage, {gap:.4f}% below highest")
