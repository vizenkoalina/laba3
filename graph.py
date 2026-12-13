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

plt.plot(n, straight, color="teal", marker="o", label="Прямой выбор")
plt.plot(n, hoare, color="hotpink", marker="o", label="Хоара")
plt.xlabel("Количество элементов")
plt.ylabel("Время (секунды)")
plt.title("Сравнение скорости сортировок")
plt.legend()
plt.grid()
plt.savefig("graph.png")
plt.show()