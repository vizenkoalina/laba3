import random

random.seed(42)

for n in range(100, 901, 100):
    with open(f"tests/{n}.txt", "w") as file:
        for i in range(n):
            value = random.randint(-1000, 1000)
            file.write(f"{value} ")

        file.write("\n")