#include <iostream>
#include <vector>

using namespace std;

// Function for Extended Euclidean Algorithm to find modular inverse
long long extendedGCD(long long a, long long b, long long &x, long long &y) {
    if (a == 0) {
        x = 0; y = 1;
        return b;
    }
    long long x1, y1;
    long long gcd = extendedGCD(b % a, a, x1, y1);
    x = y1 - (b / a) * x1;
    y = x1;
    return gcd;
}

long long modInverse(long long a, long long m) {
    long long x, y;
    long long g = extendedGCD(a, m, x, y);
    if (g != 1) return -1;
    return (x % m + m) % m;
}

int main() {
    int k;
    cout << "Enter the number of equations: ";
    cin >> k;

    vector<long long> a(k), m(k), M_part(k), y(k);
    long long M_total = 1;

    // STEP 1: Input and display equations
    cout << "\nEnter values for each equation:" << endl;
    for (int i = 0; i < k; i++) {
        cout << "For equation " << i + 1 << ", enter a" << i + 1 << " and m" << i + 1 << ": ";
        cin >> a[i] >> m[i];
        M_total *= m[i];
    }

    cout << "\n--- STEP 1: Equations ---" << endl;
    for (int i = 0; i < k; i++) {
        cout << "x \u2261 " << a[i] << " (mod " << m[i] << ")" << endl;
    }

    cout << "\nTotal M = ";
    for (int i = 0; i < k; i++) {
        cout << m[i] << (i == k - 1 ? "" : " * ");
    }
    cout << " = " << M_total << endl;

    // STEP 2: Calculate M1, M2, M3...
    cout << "\n--- STEP 2: Calculate Mi (M / mi) ---" << endl;
    for (int i = 0; i < k; i++) {
        M_part[i] = M_total / m[i];
        cout << "M" << i + 1 << " = " << M_total << " / " << m[i] << " = " << M_part[i] << endl;
    }

    // STEP 3: Calculate y1, y2, y3... (Modular Inverses)
    cout << "\n--- STEP 3: Calculate yi (Inverse of Mi mod mi) ---" << endl;
    bool possible = true;
    for (int i = 0; i < k; i++) {
        y[i] = modInverse(M_part[i], m[i]);
        if (y[i] == -1) {
            cout << "Error: Inverse for M" << i + 1 << " does not exist (mod " << m[i] << "). Moduli must be coprime." << endl;
            possible = false;
            break;
        }
        cout << "y" << i + 1 << " = inv(" << M_part[i] << " mod " << m[i] << ") = " << y[i] << endl;
    }

    if (!possible) return 0;

    // STEP 4: Summation Equation
    cout << "\n--- STEP 4: Summation Equation ---" << endl;
    cout << "x = (\u03A3 ai * Mi * yi) mod M" << endl;
    cout << "x = (";
    long long sum = 0;
    for (int i = 0; i < k; i++) {
        long long term = a[i] * M_part[i] * y[i];
        sum += term;
        cout << "(" << a[i] << "*" << M_part[i] << "*" << y[i] << ")";
        if (i != k - 1) cout << " + ";
    }
    cout << ") mod " << M_total << endl;

    // STEP 5: Final Result
    long long x_final = sum % M_total;
    cout << "x = " << sum << " mod " << M_total << endl;
    cout << "\nFinal Result: x = " << x_final << endl;

    // STEP 6: Verification
    cout << "\n--- STEP 5: Verification ---" << endl;
    for (int i = 0; i < k; i++) {
        cout << x_final << " % " << m[i] << " = " << x_final % m[i];
        if (x_final % m[i] == a[i]) {
            cout << " (Correct: matches a" << i + 1 << ")" << endl;
        } else {
            cout << " (Incorrect!)" << endl;
        }
    }

    return 0;
}