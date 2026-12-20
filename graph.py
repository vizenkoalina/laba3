import csv
import matplotlib.pyplot as plt

n = []
straight = []
hoare = []

with open("time.csv", "r") as file:
    reader = csv.reader(file)
    next(reader)
    for row in reader:
        n.append(int(row[0]))
        straight.append(float(row[1]))
        hoare.append(float(row[2]))

small_n = []
small_straight = []
small_hoare = []

for i in range(len(n)):
    if n[i] <= 50:
        small_n.append(n[i])
        small_straight.append(straight[i] * 1000000)
        small_hoare.append(hoare[i] * 1000000)

plt.figure(figsize=(12, 5))

plt.subplot(1, 2, 1)
plt.plot(n, straight, color="teal", marker="o", label="Прямой выбор")
plt.plot(n, hoare, color="hotpink", marker="o", label="Хоара")
plt.xlabel("Количество элементов")
plt.ylabel("Время (секунды)")
plt.title("Все тесты")
plt.legend()
plt.grid()

plt.subplot(1, 2, 2)
plt.plot(small_n, small_straight, color="teal", marker="o", label="Прямой выбор")
plt.plot(small_n, small_hoare, color="hotpink", marker="o", label="Хоара")
plt.xlabel("Количество элементов")
plt.ylabel("Время (микросекунды)")
plt.title("Маленькие очереди")
plt.legend()
plt.grid()

plt.tight_layout()
plt.savefig("graph.png", dpi=150)
plt.show()