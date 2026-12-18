import random
import os

random.seed(42)
os.makedirs("tests", exist_ok=True)

sizes = list(range(100, 901, 100)) + [1, 2, 3, 5, 10, 20, 50]

for n in sizes:
    with open(f"tests/{n}.txt", "w") as file:
        for i in range(n):
            value = random.randint(-1, 1)
            file.write(f"{value} ")
        file.write("\n")