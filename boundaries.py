"""Examples of insufficient bounds, not evidence that Alice wins."""
from refine import attack, reserve
from six import bound


if __name__ == "__main__":
    print("Six-clique opening without the extra turn at n=42, t=8:",
          bound(42, 8), "versus", 3**15)
    for n, k, num, den in [(42, 8, 4, 3), (72, 9, 3, 4)]:
        lhs, rhs = reserve(n, k, num, den)
        print(f"n={n}, k={k}, reserve {num}/{den}: {lhs} versus {rhs}")
    for n, k in [(56, 9), (86, 10)]:
        print(f"Attack certificate for n={n}, k={k}:", attack(k, n, 0, 0))
