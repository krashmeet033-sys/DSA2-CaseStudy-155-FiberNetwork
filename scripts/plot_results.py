import csv, sys
import matplotlib.pyplot as plt

if len(sys.argv) != 2:
    raise SystemExit("Usage: python3 scripts/plot_results.py path/to/benchmark.csv")
rows = list(csv.DictReader(open(sys.argv[1], newline="")))
for density in ("sparse", "dense"):
    subset = [r for r in rows if r["density"] == density]
    if not subset:
        continue
    x = [int(r["V"]) for r in subset]
    k = [float(r["kruskal_median_us"]) for r in subset]
    p = [float(r["prim_median_us"]) for r in subset]
    plt.figure()
    plt.plot(x, k, marker="o", label="Kruskal")
    plt.plot(x, p, marker="s", label="Prim")
    plt.xlabel("Number of vertices (V)")
    plt.ylabel("Median runtime (microseconds)")
    plt.title(f"Kruskal vs Prim — {density.capitalize()} graphs")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(f"{density}_runtime.png", dpi=160)
    print(f"Saved {density}_runtime.png")
