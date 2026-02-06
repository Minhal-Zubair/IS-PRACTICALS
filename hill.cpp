#include <iostream>
#include <vector>
#include <string>

using namespace std;

// --- Helper: Modular Arithmetic for negative numbers ---
int mod26(int x) {
    return (x % 26 + 26) % 26;
}

// --- Helper: Find Modular Inverse of a number mod 26 ---
int modInverse(int a, int m) {
    for (int x = 1; x < m; x++)
        if (mod26(a * x) == 1)
            return x;
    return -1;
}

// --- STEP 1: CALCULATE DETERMINANT ---
int getDeterminant(int k[3][3]) {
    return mod26(
        k[0][0] * (k[1][1] * k[2][2] - k[1][2] * k[2][1]) -
        k[0][1] * (k[1][0] * k[2][2] - k[1][2] * k[2][0]) +
        k[0][2] * (k[1][0] * k[2][1] - k[1][1] * k[2][0])
    );
}

// --- STEP 2: CALCULATE INVERSE MATRIX ---
void getInverseMatrix(int k[3][3], int inv[3][3]) {
    int det = getDeterminant(k);
    int d_inv = modInverse(det, 26);

    if (d_inv == -1) {
        cout << "\n[!] Error: Determinant has no modular inverse. Key is invalid." << endl;
        exit(1);
    }

    // Adjugate Matrix (Cofactor Transpose)
    int adj[3][3];
    adj[0][0] = mod26(k[1][1] * k[2][2] - k[1][2] * k[2][1]);
    adj[0][1] = mod26(-(k[0][1] * k[2][2] - k[0][2] * k[2][1]));
    adj[0][2] = mod26(k[0][1] * k[1][2] - k[0][2] * k[1][1]);

    adj[1][0] = mod26(-(k[1][0] * k[2][2] - k[1][2] * k[2][0]));
    adj[1][1] = mod26(k[0][0] * k[2][2] - k[0][2] * k[2][0]);
    adj[1][2] = mod26(-(k[0][0] * k[1][2] - k[0][2] * k[1][0]));

    adj[2][0] = mod26(k[1][0] * k[2][1] - k[1][1] * k[2][0]);
    adj[2][1] = mod26(-(k[0][0] * k[2][1] - k[0][1] * k[2][0]));
    adj[2][2] = mod26(k[0][0] * k[1][1] - k[0][1] * k[1][0]);

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            inv[i][j] = mod26(adj[i][j] * d_inv);
}

int main() {
    int key[3][3], inv[3][3];
    string msg;

    cout << "--- HILL CIPHER 3x3 STEP-BY-STEP ---" << endl;
    
    // 1. INPUT
    cout << "Enter 9 numbers for 3x3 Key Matrix: ";
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) cin >> key[i][j];

    cout << "Enter Message (Uppercase): ";
    cin >> msg;

    // Padding
    while (msg.length() % 3 != 0) msg += 'X';

    // 2. ENCRYPTION
    cout << "\n[STEP 1] Encryption" << endl;
    cout << "Formula: Cipher Vector (C) = (Key Matrix (K) * Plaintext Vector (P)) mod 26" << endl;
    
    string encrypted = "";
    for (int i = 0; i < msg.length(); i += 3) {
        for (int row = 0; row < 3; row++) {
            int sum = 0;
            for (int col = 0; col < 3; col++) {
                sum += key[row][col] * (msg[i + col] - 'A');
            }
            encrypted += (char)(mod26(sum) + 'A');
        }
    }
    cout << "Encrypted Result: " << encrypted << endl;

    // 3. FINDING INVERSE (MATHEMATICAL STEPS)
    cout << "\n[STEP 2] Preparing for Decryption (Inverse Key Calculation)" << endl;
    int det = getDeterminant(key);
    int d_inv = modInverse(det, 26);

    cout << "1. Determinant (det): " << det << endl;
    cout << "2. Formula: (det * d_inv) \u2261 1 mod 26" << endl;
    cout << "3. Modular Inverse of Determinant (d_inv): " << d_inv << endl;
    cout << "4. Formula: K^-1 = d_inv * adj(K) mod 26" << endl;

    getInverseMatrix(key, inv);
    cout << "5. Inverse Key Matrix (K^-1):" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) cout << inv[i][j] << " ";
        cout << endl;
    }

    // 4. DECRYPTION
    cout << "\n[STEP 3] Decryption" << endl;
    cout << "Formula: Plaintext Vector (P) = (Inverse Key (K^-1) * Cipher Vector (C)) mod 26" << endl;

    string decrypted = "";
    for (int i = 0; i < encrypted.length(); i += 3) {
        for (int row = 0; row < 3; row++) {
            int sum = 0;
            for (int col = 0; col < 3; col++) {
                sum += inv[row][col] * (encrypted[i + col] - 'A');
            }
            decrypted += (char)(mod26(sum) + 'A');
        }
    }
    cout << "Decrypted Result: " << decrypted << endl;

    return 0;
}