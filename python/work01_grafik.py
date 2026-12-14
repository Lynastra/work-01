import sys
import pandas as pd
import matplotlib.pyplot as plt
from matplotlib.ticker import ScalarFormatter

plt.style.use("seaborn-v0_8-whitegrid")
COLORS = {"rect": "#2a6fdb", "simpson": "#e8590c"}
NAMES = {"rect": "Метод прямоугольников", "simpson": "Формула Симпсона"}


def load(path):
    """Читает CSV, считает ускорение = время seq / время omp."""
    df = pd.read_csv(path, sep=";")
    parts = df["method"].str.split("_")
    df["kind"], df["impl"] = parts.str[0], parts.str[1]
    seq = df[df.impl == "seq"].set_index("kind")["avg_s"]
    omp = df[df.impl == "omp"].copy()
    omp["speedup"] = omp.apply(lambda r: seq[r.kind] / r.avg_s, axis=1)
    return seq, omp


def draw(axes, path, title):
    seq, omp = load(path)
    ax_s, ax_t = axes
    threads = sorted(omp["threads"].unique())

    for kind, g in omp.groupby("kind"):
        g = g.sort_values("threads")
        ax_s.plot(g.threads, g.speedup, "o-", lw=2, ms=7,
                  color=COLORS[kind], label=NAMES[kind])
        ax_t.plot(g.threads, g.avg_s, "o-", lw=2, ms=7,
                  color=COLORS[kind], label=f"{NAMES[kind]} (OpenMP)")
        ax_t.axhline(seq[kind], ls=":", color=COLORS[kind], alpha=0.7,
                     label=f"{NAMES[kind]} (послед.)")

    ax_s.plot(threads, threads, "--", color="gray", label="Идеальное ускорение")
    ax_s.set_title(f"{title}: ускорение")
    ax_s.set_ylabel("Ускорение, раз")
    ax_t.set_title(f"{title}: время выполнения")
    ax_t.set_ylabel("Время, с")

    for ax in axes:
        ax.set_xscale("log", base=2)
        ax.set_xticks(threads)
        ax.xaxis.set_major_formatter(ScalarFormatter())
        ax.set_xlabel("Число потоков")
        ax.legend(fontsize=8)


if len(sys.argv) != 3:
    sys.exit("Использование: python plot.py results_debug.csv results_release.csv")

fig, axes = plt.subplots(2, 2, figsize=(12, 9))
draw((axes[0, 0], axes[1, 0]), sys.argv[1], "Debug")
draw((axes[0, 1], axes[1, 1]), sys.argv[2], "Release")
fig.suptitle("Численное интегрирование 1/√((1+x)³), OpenMP", fontsize=15)
fig.tight_layout()
fig.savefig("speedup.png", dpi=200)
plt.show()