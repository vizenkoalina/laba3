import csv
import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit

n = []
straight_selection = []
hoare = []

with open("time.csv", "r") as file:
    reader = csv.reader(file)
    next(reader)
    for row in reader:
        n.append(int(row[0]))
        straight_selection.append(float(row[1]))
        hoare.append(float(row[2]))

n = np.array(n)
straight_selection = np.array(straight_selection)
hoare = np.array(hoare)

def quadratic(x, a, b, c):
    return a * x**2 + b * x + c

def draw_curve(x, y, color, label, scale):
    plt.plot(x, y * scale, color=color, marker="o", label=label)

    params, _ = curve_fit(quadratic, x, y * 1000000,
                          bounds=(0, np.inf))
    smooth_x = np.linspace(min(x), max(x), 300)
    smooth_y = quadratic(smooth_x, *params) / 1000000

    plt.plot(smooth_x, smooth_y * scale, color=color,
             linestyle="--", label=label + ": O(n²)")

plt.figure(figsize=(14, 5))

plt.subplot(1, 2, 1)
draw_curve(n, straight_selection, "teal", "Прямой выбор", 1)
draw_curve(n, hoare, "hotpink", "Хоара", 1)
plt.xlabel("Количество элементов")
plt.ylabel("Время (секунды)")
plt.title("Все тесты")
plt.legend()
plt.grid()

plt.subplot(1, 2, 2)
small = n <= 50
draw_curve(n[small], straight_selection[small], "teal", "Прямой выбор", 1000000)
draw_curve(n[small], hoare[small], "hotpink", "Хоара", 1000000)
plt.xlabel("Количество элементов")
plt.ylabel("Время (микросекунды)")
plt.title("Маленькие очереди")
plt.legend()
plt.grid()

plt.tight_layout()
plt.savefig("graph.png", dpi=150)
plt.show()