#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class PlayfairCipher {
private:
    char matrix[5][5];

    // Helper to find position of a character in the 5x5 matrix
    void getPosition(char c, int &row, int &col) {
        if (c == 'J') c = 'I'; // Treat J as I
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (matrix[i][j] == c) {
                    row = i;
                    col = j;
                    return;
                }
            }
        }
    }

    // Clean string: Uppercase, remove non-alphas, replace J with I
    string prepareText(string text, bool splitDuplicates = true) {
        string res = "";
        for (char c : text) {
            if (isalpha(c)) {
                res += toupper(c == 'J' ? 'I' : c);
            }
        }

        if (splitDuplicates) {
            string prepared = "";
            for (int i = 0; i < res.length(); i++) {
                prepared += res[i];
                if (i + 1 < res.length()) {
                    if (res[i] == res[i + 1]) {
                        prepared += 'X'; // Insert filler if letters are same
                    } else {
                        prepared += res[++i];
                    }
                }
            }
            if (prepared.length() % 2 != 0) prepared += 'X'; // Pad if odd
            return prepared;
        }
        return res;
    }

public:
    void generateMatrix(string key) {
        string alphabet = "ABCDEFGHIKLMNOPQRSTUVWXYZ"; // No 'J'
        string combined = prepareText(key, false) + alphabet;
        string finalKey = "";
        vector<bool> used(26, false);

        for (char c : combined) {
            if (!used[c - 'A']) {
                finalKey += c;
                used[c - 'A'] = true;
            }
        }

        int k = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                matrix[i][j] = finalKey[k++];
            }
        }
    }

    void displayMatrix() {
        cout << "\n5x5 Playfair Matrix:" << endl;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    string process(string text, bool encrypt) {
        string input = prepareText(text, encrypt);
        string output = "";
        int shift = encrypt ? 1 : 4; // Shift 1 right/down for enc, 4 (or -1) for dec

        for (int i = 0; i < input.length(); i += 2) {
            int r1, c1, r2, c2;
            getPosition(input[i], r1, c1);
            getPosition(input[i + 1], r2, c2);

            if (r1 == r2) { // Same Row
                output += matrix[r1][(c1 + shift) % 5];
                output += matrix[r2][(c2 + shift) % 5];
            } else if (c1 == c2) { // Same Column
                output += matrix[(r1 + shift) % 5][c1];
                output += matrix[(r2 + shift) % 5][c2];
            } else { // Rectangle
                output += matrix[r1][c2];
                output += matrix[r2][c1];
            }
        }
        return output;
    }
};

int main() {
    PlayfairCipher pc;
    string key, text;

    cout << "--- Playfair Cipher ---" << endl;
    cout << "Enter Key: ";
    getline(cin, key);
    pc.generateMatrix(key);
    pc.displayMatrix();

    cout << "\nEnter Message to Encrypt: ";
    getline(cin, text);

    string encrypted = pc.process(text, true);
    cout << "Encrypted Text: " << encrypted << endl;

    string decrypted = pc.process(encrypted, false);
    cout << "Decrypted Text: " << decrypted << " (Note: X may be added as filler)" << endl;

    return 0;
}