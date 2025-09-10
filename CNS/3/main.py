import math
import csv

def is_prime(x: int) -> bool:
    if x < 2: 
        return False
    if x % 2 == 0:
        return x == 2
    r = int(x**0.5)
    for f in range(3, r+1, 2):
        if x % f == 0:
            return False
    return True

def egcd(a, b):
    if b == 0:
        return (a, 1, 0)
    g, x1, y1 = egcd(b, a % b)
    return (g, y1, x1 - (a // b) * y1)

def modinv(a, m):
    g, x, _ = egcd(a, m)
    if g != 1:
        raise ValueError("no inverse")
    return x % m

def primes_upto(n=100):
    return [k for k in range(2, n+1) if is_prime(k)]

def enumerate_rows():
    rows = []
    primes = primes_upto(100)
    for p in primes:
        for q in primes:
            if p == q:
                continue
            n = p * q
            phi = (p-1) * (q-1)
            for e in range(1, 51):
                if math.gcd(e, phi) != 1:
                    continue
                try:
                    d = modinv(e, phi)
                except ValueError:
                    continue
                if 1 <= d <= 50:
                    rows.append((p, q, n, phi, e, d))
    return rows

if __name__ == "__main__":
    rows = enumerate_rows()
    print(f"Total valid table rows with d in [1,50]: {len(rows)}\n")

    with open("rsa_data.csv", "w", newline="") as csvfile:
        writer = csv.writer(csvfile)
        writer.writerow(["p", "q", "n", "phi", "e", "d"])
        writer.writerows(rows)

    print("First 30 rows (p, q, n, phi, e, d):")
    for r in rows[:30]:
        print(r)

    # Example RSA instance:
    p, q = 11, 13
    n, phi = p*q, (p-1)*(q-1)
    e, d = 11, 11
    m = 42
    c = pow(m, e, n)
    m_hat = pow(c, d, n)
    print(f"\nDemo with p={p}, q={q}, n={n}, phi={phi}, e={e}, d={d}, m={m}")
    print(f"Ciphertext c = {c}")
    print(f"Decryption m_hat = {m_hat}")
