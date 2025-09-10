
import math

def find_valid_a(limit_a, modulus):
    """
    Finds all valid values for the parameter 'a' in an Affine cipher.

    A value 'a' is valid iff gcd(a, modulus) == 1.
    """
    valid_a_values = []
    print(f"Searching for valid 'a' values where 1 <= a <= {limit_a} and gcd(a, {modulus}) = 1\n")

    for a in range(1, limit_a + 1):
        if math.gcd(a, modulus) == 1:
            valid_a_values.append(a)

    return valid_a_values


def print_affine_table(valid_a_values, modulus, b_limit):
    """
    Prints the affine cipher encryption table for each valid (a, b).
    E(x) = (a*x + b) mod modulus
    """
    for a in valid_a_values:
        for b in range(1, b_limit + 1):
            mapping = [(x, (a * x + b) % modulus) for x in range(modulus)]
            print(f"\nAffine Table for a = {a}, b = {b}:")
            print("x -> E(x)")
            for x, enc in mapping:
                print(f"{x:2} -> {enc:2}", end="  ")
            print("\n" + "-" * 40)


if __name__ == "__main__":
    A_LIMIT = 50
    MODULUS = 26  # For the standard English alphabet

    valid_a = find_valid_a(A_LIMIT, MODULUS)

    print(f"Found {len(valid_a)} valid values for 'a' in the range [1, {A_LIMIT}]:")
    print(valid_a)

    B_LIMIT = 3  # keep small for readability, increase if needed
    print(f"\nFor each of these valid 'a' values, 'b' can be any integer from 1 to {B_LIMIT}.")
    print_affine_table(valid_a, MODULUS, B_LIMIT)

