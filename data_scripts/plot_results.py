"""Draws the report charts from benchmarks/results.csv.

Needs matplotlib. Run from the project root:
    python data_scripts/plot_results.py
"""
import csv

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

STYLES = {
    "DynamicArray": ("Dynamic Array", "#D55E00", "s", ":"),
    "BST": ("BST", "#0072B2", "^", "--"),
    "AVL": ("AVL Tree", "#009E73", "o", "-"),
}

with open("benchmarks/results.csv", newline="") as f:
    rows = list(csv.DictReader(f))


def draw(ax, column, title, unit, log=False, skip=()):
    for key, (label, color, marker, line) in STYLES.items():
        if key in skip:
            continue
        data = [r for r in rows if r["structure"] == key]
        ax.plot([int(r["n"]) / 1000 for r in data],
                [float(r[column]) for r in data],
                label=label, color=color, marker=marker, linestyle=line,
                linewidth=2, markersize=6)
    ax.set_title(title + (" (log scale)" if log else ""), fontsize=11)
    ax.set_xlabel("Records (thousands)")
    ax.set_ylabel(unit)
    ax.set_xticks([10, 25, 50, 100])
    if log:
        ax.set_yscale("log")
    else:
        ax.set_ylim(bottom=0)
    ax.grid(True, color="#dddddd", linewidth=0.7)
    ax.set_axisbelow(True)
    ax.spines[["top", "right"]].set_visible(False)


def save(fig, handles_from, path):
    handles, labels = handles_from.get_legend_handles_labels()
    fig.legend(handles, labels, loc="upper center", ncol=3, frameon=False)
    fig.tight_layout(rect=(0, 0, 1, 0.94))
    fig.savefig(path, dpi=180)
    print("Saved", path)


fig, axes = plt.subplots(2, 3, figsize=(12, 7))
draw(axes[0][0], "insert_random_ms", "Insert all, random order", "ms")
draw(axes[0][1], "insert_sorted_ms", "Insert all, sorted IDs", "ms", log=True)
draw(axes[0][2], "find_1000_ms", "1,000 exact searches", "ms", log=True)
draw(axes[1][0], "category_100_ms", "100 category searches", "ms")
draw(axes[1][1], "location_100_ms", "100 location searches", "ms")
draw(axes[1][2], "mixed_10000_ms", "10,000 mixed operations", "ms")
save(fig, axes[0][0], "benchmarks/time_plots.png")

fig, axes = plt.subplots(1, 2, figsize=(9, 4))
draw(axes[0], "peak_ram_mb", "Peak RAM", "MB")
draw(axes[1], "height_sorted", "Tree height, sorted IDs", "levels", log=True,
     skip=("DynamicArray",))
save(fig, axes[0], "benchmarks/memory_height_plots.png")
