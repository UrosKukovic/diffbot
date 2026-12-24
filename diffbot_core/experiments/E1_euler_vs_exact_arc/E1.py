import csv
from pathlib import Path
import matplotlib.pyplot as plt

data_dir = Path("src/diffbot/diffbot_core/experiments/E1_euler_vs_exact_arc")
csv_path = data_dir / "euler_error.csv"
svg_path = data_dir / "euler_error.svg"

steps = []
errors = []

with csv_path.open(newline="") as f:
    reader = csv.DictReader(f)
    for row in reader:
        steps.append(int(row["steps"]))
        errors.append(float(row["position_error"]))

plt.figure(figsize=(6, 4))
plt.plot(steps, errors, marker="o", linewidth=2, label="position error")

plt.xticks(steps)
plt.xlabel("Number of steps")
plt.ylabel("Position error [m]")
plt.title("Euler vs Exact-Arc Position Error")
plt.grid(True, linestyle="--", alpha=0.5)
plt.legend()

plt.tight_layout()
plt.savefig(svg_path, format="svg")
print(f"Saved {svg_path}")