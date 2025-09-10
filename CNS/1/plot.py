import numpy as np
import matplotlib.pyplot as plt
import random

def gcd_iterations(a, b):
    """
    Computes the number of iterations for Euclid's algorithm.
    Swaps a and b if a < b to ensure consistency.
    """
    if a < b:
        a, b = b, a
        
    iterations = 0
    while b:
        a, b = b, a % b
        iterations += 1
    return iterations

def analyze_same_digits(max_digits=50, samples_per_digit=100):
    """
    Analyzes average iterations when both numbers have n digits.
    """
    avg_iterations = []
    digit_counts = range(1, max_digits + 1)

    print("Running analysis for inputs with the same number of digits...")
    for n in digit_counts:
        total_iter = 0
        min_val = 10**(n - 1)
        max_val = 10**n - 1
        for _ in range(samples_per_digit):
            num1 = random.randint(min_val, max_val)
            num2 = random.randint(min_val, max_val)
            total_iter += gcd_iterations(num1, num2)
        avg_iterations.append(total_iter / samples_per_digit)
    
    return digit_counts, avg_iterations

def analyze_fixed_first_digit(fixed_digits=10, max_digits=50, samples_per_digit=100):
    """
    Analyzes average iterations when one number is fixed at n digits
    and the other varies from n to max_digits.
    """
    avg_iterations = []
    digit_counts = range(fixed_digits, max_digits + 1)
    
    print(f"Running analysis for one input fixed at {fixed_digits} digits...")
    fixed_min = 10**(fixed_digits - 1)
    fixed_max = 10**fixed_digits - 1

    for n in digit_counts:
        total_iter = 0
        varying_min = 10**(n - 1)
        varying_max = 10**n - 1
        for _ in range(samples_per_digit):
            num1 = random.randint(fixed_min, fixed_max)
            num2 = random.randint(varying_min, varying_max)
            total_iter += gcd_iterations(num1, num2)
        avg_iterations.append(total_iter / samples_per_digit)
        
    return digit_counts, avg_iterations

def plot_results(x_data, y_data, title, xlabel, ylabel, filename):
    """
    Generates and saves a plot.
    """
    plt.style.use('seaborn-v0_8-whitegrid')
    fig, ax = plt.subplots(figsize=(10, 6))
    
    ax.plot(x_data, y_data, marker='o', linestyle='-', color='b', markersize=4)
    
    ax.set_title(title, fontsize=16)
    ax.set_xlabel(xlabel, fontsize=12)
    ax.set_ylabel(ylabel, fontsize=12)
    
    plt.tight_layout()
    plt.savefig(filename)
    print(f"Plot saved as {filename}")

if __name__ == "__main__":
    # --- Analysis for part (a) ---
    x1, y1 = analyze_same_digits(max_digits=50)
    plot_results(
        x1, y1,
        "Euclid's Algorithm Performance: Same Number of Digits",
        "Number of Digits in Both Inputs",
        "Average Number of Iterations",
        "plot1.png"
    )

    # --- Analysis for part (b) ---
    FIXED_N = 10
    x2, y2 = analyze_fixed_first_digit(fixed_digits=FIXED_N, max_digits=50)
    plot_results(
        x2, y2,
        f"Euclid's Algorithm Performance: One Input Fixed at {FIXED_N} Digits",
        f"Number of Digits in Second Input (First is {FIXED_N} digits)",
        "Average Number of Iterations",
        "plot2.png"
    )


