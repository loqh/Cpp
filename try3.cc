#include <iostream>
#include <string>
using namespace std;

int main() {
    const int rows = 6, cols = 20;
    string arr[rows][cols] = {
        {"#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#"}
    };

    int pRow = 4, pCol = 2;      // Player starts near the bottom-left
    int doorRow = 4, doorCol = 19; // Door on the right side
    int rainRow = 0;               // Rain starts at the top row (0) and moves down
    bool rainActive = true;
    int steps = 0;

    // Helper lambda to draw the grid cleanly on every turn
    auto drawGrid = [&]() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == pRow && j == pCol) {
                    cout << "𐀪"; // Player
                } else if (i == doorRow && j == doorCol) {
                    cout << "D"; // Door
                } else if (rainActive && i == rainRow && j > 0 && j < cols - 1) {
                    // Light star button directly above the player's starting column
                    if (j == 2) {
                        cout << "✦";
                    } else {
                        cout << "*"; // Dark rain stars
                    }
                } else {
                    cout << arr[i][j];
                }
            }
            cout << endl;
        }
    };

    cout << "Reach the Door (D) on the right before the rain (*) hits you!" << endl;
    cout << "Hint: Touch the bright star (✦) above you to stop the rain.\n" << endl;
    drawGrid();

    while (true) {
        char move;
        cout << "Move (w/a/s/d): ";
        cin >> move;

        int nextRow = pRow;
        int nextCol = pCol;
        if (move == 'w') nextRow--;
        if (move == 's') nextRow++;
        if (move == 'a') nextCol--;
        if (move == 'd') nextCol++;

        // Allow movement if it's not a wall, OR if it's the Door
        if ((nextRow == doorRow && nextCol == doorCol) || arr[nextRow][nextCol] != "#") {
            pRow = nextRow;
            pCol = nextCol;
            steps++;
        }

        // Check if player hit the bright star button (✦) in column 2
        if (rainActive && pCol == 2 && (pRow == rainRow || pRow == rainRow + 1)) {
            rainActive = false;
            cout << "\n>>> CLICK! You pressed the light star (✦)! The rain stopped! <<<\n" << endl;
        }

        // Move the rain down 1 row per step
        if (rainActive) {
            rainRow++;
        }

        // Check again if rain landed directly on the bright star button
        if (rainActive && pCol == 2 && pRow == rainRow) {
            rainActive = false;
            cout << "\n>>> CLICK! You pressed the light star (✦)! The rain stopped! <<<\n" << endl;
        }

        drawGrid();

        // Win condition: Reached the door
        if (pRow == doorRow && pCol == doorCol) {
            cout << "\n🎉 YOU WIN! You reached the door safely in " << steps << " steps!" << endl;
            break;
        }

        // Lose condition: Rain reaches the player's row (occurs on step 4 if rain isn't stopped)
        if (rainActive && rainRow >= pRow) {
            cout << "\n💧 GAME OVER! The rain caught you at step " << steps << "!" << endl;
            break;
        }
    }

    return 0;
}
