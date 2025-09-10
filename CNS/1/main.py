def gcd(a, b):
    """Computes GCD of a and b using Euclid's algorithm and counts iterations."""
    iterations = 0
    while b:
        a, b = b, a % b
        iterations += 1
    return a, iterations

if __name__ == "__main__":
    test_cases = [(48, 18), (101, 103), (56, 98), (12345, 67890)]

    print("--- Checking Property: GCD(a, b) = GCD(b, a) ---")
    for a, b in test_cases:
        gcd_ab, iter_ab = gcd(a, b)
        gcd_ba, iter_ba = gcd(b, a)

        print(f"\nInputs: a={a}, b={b}")
        print(f"GCD({a}, {b}) = {gcd_ab} (found in {iter_ab} iterations)")
        print(f"GCD({b}, {a}) = {gcd_ba} (found in {iter_ba} iterations)")
        
        if gcd_ab == gcd_ba:
            print("Result: The GCDs are equal. Property holds.")
        else:
            print("Result: ERROR! GCDs are not equal.")
