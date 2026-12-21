#include <iostream>
#include <string>
using namespace std;

int main() {
    const int rows = 6, cols = 20;

    // Changed from char to string so multi-byte emojis work
    string arr[rows][cols] = {
        {"#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#"}
    };
    int pRow = 2, pCol = 2;
    arr[2][2] = "𐀪";

    // Initial print
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << arr[i][j];
        }
        cout << endl;
    }

    while (true) {
        char move;
        cin >> move;
        int row1 = pRow;
        int col1 = pCol;
        if (move == 'w') row1--;
        if (move == 's') row1++;
        if (move == 'a') col1--;
        if (move == 'd') col1++;

        if (arr[row1][col1] != "#") {
            arr[pRow][pCol] = ".";
            pRow = row1;
            pCol = col1;

            arr[pRow][pCol] = "𐀪";
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << arr[i][j];
            }
            cout << endl;
        }
    }

    return 0;
}
