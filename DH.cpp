#include <iostream>
#include <iomanip>

using namespace std;

// Function for Modular Exponentiation: (base^exp) % mod
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (__int128)res * base % mod;
        base = (__int128)base * base % mod;
        exp = exp / 2;
    }
    return res;
}

int main() {
    long long P, G, a, b, x, y, ka, kb;

    cout << "===========================================" << endl;
    cout << "   DIFFIE-HELLMAN KEY EXCHANGE (STEP-BY-STEP)" << endl;
    cout << "===========================================" << endl;

    // --- STEP 1: PUBLIC PARAMETERS ---
    cout << "\n[STEP 1] Publicly Agreed Parameters:" << endl;
    cout << "Enter a prime number (P): ";
    cin >> P;
    cout << "Enter a primitive root of P (G): ";
    cin >> G;

    // --- STEP 2: ALICE'S PRIVATE & PUBLIC KEY ---
    cout << "\n[STEP 2] Alice's Generation:" << endl;
    cout << "Enter Alice's Private Key (a): ";
    cin >> a;
    
    // Formula: x = (G^a) mod P
    x = power(G, a, P);
    cout << "Formula: x = (G^a) mod P" << endl;
    cout << "Calculation: (" << G << "^" << a << ") mod " << P << endl;
    cout << "Alice's Public Value (x): " << x << endl;

    // --- STEP 3: BOB'S PRIVATE & PUBLIC KEY ---
    cout << "\n[STEP 3] Bob's Generation:" << endl;
    cout << "Enter Bob's Private Key (b): ";
    cin >> b;
    
    // Formula: y = (G^b) mod P
    y = power(G, b, P);
    cout << "Formula: y = (G^b) mod P" << endl;
    cout << "Calculation: (" << G << "^" << b << ") mod " << P << endl;
    cout << "Bob's Public Value (y): " << y << endl;

    // --- STEP 4: KEY EXCHANGE ---
    cout << "\n[STEP 4] Exchange and Shared Secret Calculation:" << endl;
    cout << "-----------------------------------------------" << endl;
    
    // Alice receives 'y' and computes secret
    cout << "Alice receives Bob's public value: " << y << endl;
    ka = power(y, a, P);
    cout << "Alice's Secret (ka) = (y^a) mod P" << endl;
    cout << "Calculation: (" << y << "^" << a << ") mod " << P << " = " << ka << endl;

    // Bob receives 'x' and computes secret
    cout << "\nBob receives Alice's public value: " << x << endl;
    kb = power(x, b, P);
    cout << "Bob's Secret (kb) = (x^b) mod P" << endl;
    cout << "Calculation: (" << x << "^" << b << ") mod " << P << " = " << kb << endl;

    // --- STEP 5: VERIFICATION ---
    cout << "\n[STEP 5] Final Verification:" << endl;
    cout << "-----------------------------------------------" << endl;
    if (ka == kb) {
        cout << "SUCCESS: Both keys match! Shared Secret Key = " << ka << endl;
        cout << "Mathematical Proof: (G^b)^a mod P = (G^a)^b mod P" << endl;
    } else {
        cout << "FAILURE: Keys do not match. Check if P is prime." << endl;
    }

    return 0;
}