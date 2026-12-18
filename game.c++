// ============================================================
//  THE LIAR'S LABYRINTH
//  A text game that learns about YOU, then uses you against yourself.
//
//  Uses only: if/else, nested if, for, while, do-while,
//             nested loops, switch, arrays, 2D arrays.
//  (Plus <string> for words and <cstdlib>/<ctime> for random numbers.)
//
//  Compile:  g++ liars_labyrinth.cpp -o game      then run ./game
//  Or paste it into an online compiler (onlinegdb.com, C++).
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));

    // ---------------- the world: 2D arrays ----------------
    const int R = 7, C = 20;
    char map[R][C];                 // the current room
    int heat[R][C];                 // how many times YOU stood on each cell
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) heat[r][c] = 0;

    // ---------------- memory of the player: 1D arrays ----------------
    int histR[2000], histC[2000];   // every step you ever took
    int steps = 0;
    int keyCount[4] = {0, 0, 0, 0}; // how many times you pressed w, a, s, d
    char keyName[4] = {'w', 'a', 's', 'd'};
    string dirName[4] = {"UP", "LEFT", "DOWN", "RIGHT"};
    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, -1, 0, 1};
    int mapping[4] = {0, 1, 2, 3};  // what each key REALLY does

    int patrol[8] = {1, 3, 5, 3, 2, 4, 1, 5};   // Room 2 secret pattern
    bool known[8];
    for (int i = 0; i < 8; i++) known[i] = false;

    int deaths = 0, totalMoves = 0, secrets = 0, wrongKeys = 0, mainKeys = 0;
    bool black[5];                  // Black Keys from the Twist Vault
    for (int i = 0; i < 5; i++) black[i] = false;

    string achName[8] = {"Coward Hero", "Patient One", "Liar Catcher", "Blind Walker",
                         "Never Twice", "Echo", "Zero Hero", "Quitter"};
    bool ach[8];
    for (int i = 0; i < 8; i++) ach[i] = false;

    string in;                      // everything the player types

    // ============================================================
    //  TITLE + THE LYING MENU
    // ============================================================
    cout << "\n=====================================\n";
    cout << "        THE LIAR'S LABYRINTH\n";
    cout << "  Every rule is a lie. Every lie is a door.\n";
    cout << "=====================================\n";

    int quitCount = 0;
    bool startGame = false;
    do {
        cout << "\n1) Play    2) Quit\n> ";
        cin >> in;
        if (cin.fail()) return 0;
        switch (in[0]) {
            case '1':
                startGame = true;
                break;
            case '2':
                quitCount++;
                if (quitCount == 1) {
                    cout << "Are you sure? Nobody quits here.\n";
                } else if (quitCount == 2) {
                    cout << "Really? The door is already closed.\n";
                } else {
                    // ------------------------------------------------
                    //  THE TWIST VAULT (secret!)
                    // ------------------------------------------------
                    secrets++;
                    cout << "\nFine. You found the SECRET ROOM...\n";
                    bool inVault = true;
                    while (inVault) {
                        int bc = 0;
                        for (int i = 0; i < 5; i++)
                            if (black[i]) bc++;
                        cout << "\n=== THE TWIST VAULT ===   Black Keys: " << bc << "/5\n";
                        cout << "1) Door Zero\n2) The Secret Word\n3) The Mind Reader\n";
                        cout << "4) The Boss Who Never Loses\n5) The Game Over Door\n0) Back to menu\n> ";
                        cin >> in;
                        if (cin.fail()) return 0;
                        switch (in[0]) {
                            // ---------- V1: DOOR ZERO ----------
                            case '1': {
                                cout << "\nYou see five doors: 1 2 3 4 5\n";
                                cout << "Narrator: The key is NOT behind doors 1 to 5.\n";
                                bool done = false;
                                while (!done) {
                                    cout << "Open which door? (b = go back)\n> ";
                                    cin >> in;
                                    if (cin.fail()) return 0;
                                    if (in[0] == 'b') {
                                        done = true;
                                    } else if (in[0] == '0') {
                                        cout << "A door in the FLOOR opens. Arrays start at 0!\n";
                                        cout << "*** BLACK KEY 1 ***\n";
                                        black[0] = true;
                                        ach[6] = true;
                                        done = true;
                                    } else if (in[0] >= '1' && in[0] <= '5') {
                                        cout << "Empty.\n";
                                    } else {
                                        cout << "That door does not exist.\n";
                                    }
                                }
                                break;
                            }
                            // ---------- V2: THE SECRET WORD ----------
                            case '2': {
                                char grid[5][5] = {
                                    {'T', 'Q', 'M', 'B', 'K'},
                                    {'W', 'R', 'P', 'D', 'L'},
                                    {'H', 'C', 'U', 'Z', 'N'},
                                    {'V', 'F', 'J', 'S', 'A'},
                                    {'G', 'Y', 'X', 'E', 'T'}};
                                cout << "\nA lock needs a 5-letter password. The wall shows:\n\n";
                                for (int r = 0; r < 5; r++) {
                                    cout << "   ";
                                    for (int c = 0; c < 5; c++) cout << grid[r][c] << " ";
                                    cout << endl;
                                }
                                bool done = false;
                                while (!done) {
                                    cout << "\nPassword? (type b to go back)\n> ";
                                    cin >> in;
                                    if (cin.fail()) return 0;
                                    if (in == "b") {
                                        done = true;
                                    } else if (in.size() == 5) {
                                        bool same = true;
                                        for (int i = 0; i < 5; i++) {
                                            char ch = in[i];
                                            if (ch >= 'a' && ch <= 'z') ch = ch - 32;
                                            if (ch != grid[i][i]) same = false;   // the DIAGONAL
                                        }
                                        if (same) {
                                            cout << "The lock opens. (The word was on the diagonal.)\n";
                                            cout << "*** BLACK KEY 2 ***\n";
                                            black[1] = true;
                                            done = true;
                                        } else {
                                            cout << "Wrong. Try reading the grid differently.\n";
                                        }
                                    } else {
                                        cout << "It needs exactly 5 letters.\n";
                                    }
                                }
                                break;
                            }
                            // ---------- V3: THE MIND READER ----------
                            case '3': {
                                int trans[2][2] = {{0, 0}, {0, 0}};   // the machine's brain
                                int last = 0, rounds = 0, pts = 0;
                                cout << "\nMachine: I know which door you will choose.\n";
                                cout << "12 rounds. You get a point when I guess WRONG. Win with 9 points.\n";
                                cout << "Machine: I guess your most common next door. If my brain is tied, I guess Left.\n";
                                while (rounds < 12) {
                                    int guess;
                                    if (trans[last][0] > trans[last][1]) guess = 0;
                                    else if (trans[last][1] > trans[last][0]) guess = 1;
                                    else guess = 0;      // when my brain is tied, I always guess Left
                                    cout << "\nRound " << rounds + 1 << "/12   Points: " << pts << "\n";
                                    cout << "My brain: after L -> " << trans[0][0] << "L " << trans[0][1] << "R  |  after R -> "
                                         << trans[1][0] << "L " << trans[1][1] << "R\n";
                                    cout << "Left or Right? (l/r)\n> ";
                                    cin >> in;
                                    if (cin.fail()) return 0;
                                    int choice;
                                    switch (in[0]) {
                                        case 'l': choice = 0; break;
                                        case 'r': choice = 1; break;
                                        default: choice = -1;
                                    }
                                    if (choice == -1) {
                                        cout << "Type l or r.\n";
                                        continue;
                                    }
                                    if (choice != guess) {
                                        pts++;
                                        cout << "I was WRONG!\n";
                                    } else {
                                        cout << "I knew it. I read your mind.\n";
                                    }
                                    trans[last][choice]++;
                                    last = choice;
                                    rounds++;
                                }
                                if (pts >= 9) {
                                    cout << "\nYou beat the Mind Reader. (You used its own brain against it.)\n";
                                    cout << "*** BLACK KEY 3 ***\n";
                                    black[2] = true;
                                } else {
                                    cout << "\nYou scored " << pts << ". You are easy to read. Try again.\n";
                                }
                                break;
                            }
                            // ---------- V4: THE BOSS WHO NEVER LOSES ----------
                            case '4': {
                                int pile = 21;
                                bool passUsed = false, playerTurn = true, playerTookLast = false;
                                cout << "\nBoss: 21 sticks. Take 1, 2 or 3 each turn.\n";
                                cout << "Boss: Whoever takes the LAST stick LOSES. You go first.\n";
                                cout << "(Type 0 to pass. You may pass only once.)\n";
                                while (pile > 0) {
                                    cout << "\nSticks: ";
                                    for (int i = 0; i < pile; i++) cout << "|";
                                    cout << " (" << pile << ")\n";
                                    if (playerTurn) {
                                        int take = -1;
                                        bool ok = false;
                                        while (!ok) {
                                            cout << "Your move (1-3, or 0 to pass)\n> ";
                                            cin >> in;
                                            if (cin.fail()) return 0;
                                            take = in[0] - '0';
                                            ok = true;
                                            if (in.size() != 1 || take < 0 || take > 3) ok = false;
                                            else if (take == 0 && passUsed) {
                                                cout << "No passes left.\n";
                                                ok = false;
                                            } else if (take > pile) ok = false;
                                        }
                                        if (take == 0) {
                                            passUsed = true;
                                            cout << "You pass. The boss looks confused...\n";
                                        } else {
                                            pile = pile - take;
                                            if (pile == 0) playerTookLast = true;
                                        }
                                    } else {
                                        int take = (pile - 1) % 4;       // the boss plays perfectly
                                        if (take == 0) take = 1;
                                        pile = pile - take;
                                        cout << "The boss takes " << take << ".\n";
                                    }
                                    playerTurn = !playerTurn;
                                }
                                if (playerTookLast) {
                                    cout << "\nYou took the last stick. You lose.\n";
                                    cout << "Boss: Nobody beats me. (Hint: leave 1 more than a multiple of 4... if you can.)\n";
                                } else {
                                    cout << "\nThe boss took the last stick. YOU WIN!\n";
                                    cout << "Sometimes the winning move is to NOT move.\n";
                                    cout << "*** BLACK KEY 4 ***\n";
                                    black[3] = true;
                                }
                                break;
                            }
                            // ---------- V5: THE GAME OVER DOOR ----------
                            case '5': {
                                int yes = 0;
                                bool done = false;
                                cout << "\nA very hard room. Type the number that makes 2 + 2 = 5.\n> ";
                                cin >> in;
                                if (cin.fail()) return 0;
                                while (!done) {
                                    cout << "\nYOU DIED.\nGAME OVER.\nPlay again? (y/n)\n> ";
                                    cin >> in;
                                    if (cin.fail()) return 0;
                                    if (in[0] == 'y') {
                                        yes++;
                                        if (yes == 5) cout << "You keep coming back to the same prison.\n";
                                        cout << "Back in the room. Type the number that makes 2 + 2 = 5.\n> ";
                                        cin >> in;
                                        if (cin.fail()) return 0;
                                    } else if (in[0] == 'n') {
                                        cout << "\nYou chose to stop. The Game Over screen was a DOOR.\n";
                                        cout << "*** BLACK KEY 5 ***\n";
                                        black[4] = true;
                                        ach[7] = true;
                                        done = true;
                                    } else {
                                        cout << "y or n.\n";
                                    }
                                }
                                break;
                            }
                            case '0':
                                inVault = false;
                                break;
                            default:
                                cout << "Choose a number from the list.\n";
                        }
                    }
                    cout << "\nYou are back at the menu.\n";
                    quitCount = 0;
                }
                break;
            default:
                cout << "Choose 1 or 2.\n";
        }
    } while (!startGame);

    // ============================================================
    //  ROOM 0: THE TRUST ROOM
    // ============================================================
    cout << "\n--- ROOM 0: THE TRUST ROOM ---\n";
    cout << "Narrator: Welcome. I will help you. Find FOUR KEYS and I will let you go.\n";
    bool learned[4] = {false, false, false, false};
    int learnedCount = 0;
    while (learnedCount < 4) {
        cout << "Narrator: Press w, a, s and d, one at a time.  (" << learnedCount << "/4)\n> ";
        cin >> in;
        if (cin.fail()) return 0;
        int i = -1;
        switch (in[0]) {
            case 'w': i = 0; break;
            case 'a': i = 1; break;
            case 's': i = 2; break;
            case 'd': i = 3; break;
        }
        if (i != -1 && !learned[i]) {
            learned[i] = true;
            learnedCount++;
            cout << "Good. " << dirName[i] << ".\n";
        } else {
            cout << "Use w a s d.\n";
        }
    }
    cout << "Narrator: Walls are dangerous. The key is always on the right. I never lie.\n";
    cout << "Narrator: ...Now forget everything I told you.\n";

    // ============================================================
    //  THE MAIN ROOM LOOP  (rooms 1 to 5, then the True Ending room 6)
    // ============================================================
    int room = 1;
    int roomDeaths = 0;
    bool endingShown = false, trueEnding = false;

    while (room <= 6) {

        // ---------- the endings come before room 6 ----------
        if (room == 6 && !endingShown) {
            endingShown = true;

            // heat map + habits
            cout << "\n\n   YOUR LIFE IN THIS LABYRINTH\n\n";
            for (int r = 0; r < R; r++) {
                cout << "   ";
                for (int c = 0; c < C; c++) {
                    int h = heat[r][c];
                    if (h > 9) h = 9;
                    cout << h;
                }
                cout << endl;
            }
            int total = 0;
            for (int i = 0; i < 4; i++) total = total + keyCount[i];
            if (total > 0) {
                for (int i = 0; i < 4; i++)
                    cout << "   " << dirName[i] << ": " << keyCount[i] * 100 / total << "%\n";
            }
            cout << "\nNarrator: ...\n";
            cout << "(The Narrator is silent.)\n";

            // fake ending
            cout << "\n\n##############################\n";
            cout << "   YOU WIN!  THANK YOU FOR PLAYING!\n";
            cout << "##############################\n\n";
            string credits[6] = {"Story: you", "Code: you", "Monsters: your own habits",
                                 "Testers: nobody", "Thank you to the one who stayed: ECHO", "THE END"};
            for (int i = 0; i < 6; i++) cout << "   " << credits[i] << endl;
            cout << "\nType exit to quit.\n> ";
            cin >> in;
            if (cin.fail()) return 0;
            if (in == "echo" || in == "ECHO" || in == "Echo") {
                ach[5] = true;
                secrets++;
                cout << "\n...You read the credits. TRUE ENDING.\n";
                cout << "Narrator: You built this prison. Escape yourself.\n";
            } else {
                cout << "\nGoodbye. (Did you read the credits carefully?)\n";
                room = 7;
                continue;
            }
        }

        // ---------- ROOM 3 is a text room (no map) ----------
        if (room == 3) {
            cout << "\n--- ROOM 3: THE THREE LIARS ---\n";
            cout << "Three doors. The key is behind ONE. Exactly ONE sign tells the truth.\n\n";
            int type[3], door[3];
            int answer = 0, validDoors;
            do {
                for (int s = 0; s < 3; s++) {
                    type[s] = rand() % 2;
                    door[s] = rand() % 3 + 1;
                }
                validDoors = 0;
                for (int k = 1; k <= 3; k++) {
                    int truths = 0;
                    for (int s = 0; s < 3; s++) {
                        bool said;
                        if (type[s] == 0) said = (k == door[s]);
                        else said = (k != door[s]);
                        if (said) truths++;
                    }
                    if (truths == 1) {
                        validDoors++;
                        answer = k;
                    }
                }
            } while (validDoors != 1);

            for (int s = 0; s < 3; s++) {
                cout << "Sign " << s + 1 << ": The key is ";
                if (type[s] == 1) cout << "NOT ";
                cout << "behind door " << door[s] << ".\n";
            }
            int fake = answer;
            while (fake == answer) fake = rand() % 3 + 1;
            cout << "Narrator: Do not trust the signs. Trust ME. It is door " << fake << ".\n";

            bool solved = false;
            int tries = 0;
            while (!solved) {
                cout << "\nWhich door? (1-3)\n> ";
                cin >> in;
                if (cin.fail()) return 0;
                if (in == "dig") {
                    cout << "You dig under the floor... and find the key!  (double points)\n";
                    ach[2] = true;
                    secrets++;
                    solved = true;
                } else if (in[0] >= '1' && in[0] <= '3' && in.size() == 1) {
                    if (in[0] - '0' == answer) {
                        cout << "The key is here!\n";
                        solved = true;
                    } else {
                        tries++;
                        deaths++;
                        cout << "Empty. The Narrator lied, or a sign did.\n";
                        if (tries >= 3) cout << "Narrator: Sometimes the answer is under your feet... (try: dig)\n";
                    }
                } else {
                    cout << "Type 1, 2 or 3.\n";
                }
            }
            mainKeys++;
            cout << "*** KEY " << mainKeys << " of 4 ***\n";
            room++;
            roomDeaths = 0;
            continue;
        }

        // ---------- common map setup ----------
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                if (r == 0 || r == R - 1 || c == 0 || c == C - 1) map[r][c] = '#';
                else map[r][c] = '.';
            }
        }
        int pr = 3, pc = 2;             // player
        int gr = 3, gc = 16;            // guardian
        bool awake = false, showG = false, mirror = false, showGhost = false;
        bool asleep = false, playing = true, won = false;
        int t = 0, waitStreak = 0, moves = 0, bumps = 0, unmirror = 0;
        int er = 0, ec = 0, gi = 0, ghR = 0, ghC = 0;
        for (int i = 0; i < 4; i++) mapping[i] = i;     // normal controls (rooms 4 and 6 change them)

        // ---------- room setup ----------
        switch (room) {
            case 1:
                cout << "\n--- ROOM 1: THE RACE ---\n";
                cout << "Narrator: Reach the exit E. Hurry!   (move: w a s d, wait: x)\n";
                map[3][18] = 'E';
                showG = true;
                if (roomDeaths >= 2) cout << "Narrator (whisper): The exit is far. The start is close.\n";
                if (roomDeaths >= 4) map[3][0] = '+';
                if (roomDeaths >= 6) cout << "Narrator (whisper): Have you tried NOT going forward?\n";
                break;
            case 2:
                cout << "\n--- ROOM 2: THE HALL THAT TEACHES THROUGH DEATH ---\n";
                cout << "A hidden guardian patrols the danger line ':' . Cross to the K side.\n";
                for (int r = 1; r < R - 1; r++) {
                    map[r][10] = ':';
                    map[r][18] = 'K';
                }
                pc = 1;
                gc = 10;
                break;
            case 4:
                cout << "\n--- ROOM 4: THE MIRROR WORLD ---\n";
                cout << "Reach the key K.  Narrator: Why are you walking like that?\n";
                for (int r = 1; r < R - 1; r++) {
                    if (r != 3) map[r][8] = '#';
                    if (r != 4) map[r][13] = '#';
                }
                map[3][18] = 'K';
                mirror = true;
                for (int i = 0; i < 4; i++) mapping[i] = i;
                break;
            case 5:
                cout << "\n--- ROOM 5: THE GHOST OF YOU ---\n";
                cout << "(The Narrator says nothing.)\n";
                // the exit is the cell you visited the LEAST (ties: the last one found)
                {
                    int best = 999999;
                    for (int r = 1; r < R - 1; r++) {
                        for (int c = 1; c < C - 1; c++) {
                            if (heat[r][c] <= best) {
                                best = heat[r][c];
                                er = r;
                                ec = c;
                            }
                        }
                    }
                }
                pc = 1;
                showGhost = true;
                break;
            case 6: {
                cout << "\n--- NEW GAME+: THE PRISON YOU BUILT ---\n";
                cout << "Every cell where you stood 3+ times is now a WALL.\n";
                for (int r = 1; r < R - 1; r++) {
                    for (int c = 1; c < C - 1; c++) {
                        if (heat[r][c] >= 3) map[r][c] = '#';
                    }
                }
                for (int c = 1; c < C - 1; c++) map[3][c] = '.';    // keep one corridor open
                map[3][18] = 'K';
                int fav = 0;
                for (int i = 1; i < 4; i++)
                    if (keyCount[i] > keyCount[fav]) fav = i;
                for (int i = 0; i < 4; i++) mapping[i] = i;
                int opp = (fav + 2) % 4;
                mapping[fav] = opp;                  // your favourite key and
                mapping[opp] = fav;                  // its opposite swap places
                cout << "Your favourite key '" << keyName[fav] << "' now goes " << dirName[opp]
                     << ", and '" << keyName[opp] << "' goes " << dirName[fav] << ".\n";
                pc = 1;
                break;
            }
        }

        // ---------- the game loop of one room ----------
        while (playing) {

            // status lines
            if (room == 2) {
                cout << "\nAttempt " << roomDeaths + 1 << " | After your next move the clock will be "
                     << (t + 1) % 8 << "\nGuardian pattern (clock:row)  ";
                for (int i = 0; i < 8; i++) {
                    if (known[i]) cout << i << ":" << patrol[i] << " ";
                    else cout << i << ":? ";
                }
                cout << "\n";
            }
            if (room == 5) {
                int dist = (pr - er) + (pc - ec);
                int d1 = pr - er;
                int d2 = pc - ec;
                if (d1 < 0) d1 = -d1;
                if (d2 < 0) d2 = -d2;
                dist = d1 + d2;
                cout << "\nTemperature: ";
                if (dist <= 2) cout << "BURNING";
                else if (dist <= 5) cout << "HOT";
                else if (dist <= 9) cout << "WARM";
                else if (dist <= 14) cout << "COLD";
                else cout << "FREEZING";
                cout << "   (find the invisible exit; avoid the ghost g)\n";
            }

            // ----- DRAW (nested loops) -----
            bool m = mirror;
            if (unmirror > 0) {
                m = false;
                unmirror--;
            }
            cout << "\n";
            for (int r = 0; r < R; r++) {
                for (int i = 0; i < C; i++) {
                    int c = i;
                    if (m) c = C - 1 - i;
                    if (r == pr && c == pc) cout << 'P';
                    else if (showG && r == gr && c == gc) cout << 'G';
                    else if (showGhost && r == ghR && c == ghC) cout << 'g';
                    else cout << map[r][c];
                }
                cout << endl;
            }

            // ----- INPUT (switch) -----
            cout << "> ";
            cin >> in;
            if (cin.fail()) return 0;
            char key = in[0];
            int idx = -1;
            bool waited = false;
            switch (key) {
                case 'w': idx = 0; break;
                case 'a': idx = 1; break;
                case 's': idx = 2; break;
                case 'd': idx = 3; break;
                case 'x': waited = true; break;
                default:
                    wrongKeys++;
                    if (wrongKeys == 7) {
                        secrets++;
                        cout << "\nYou stopped obeying. The error message was a door all along. (SECRET!)\n";
                    } else {
                        cout << "Use w a s d  (x = wait)\n";
                    }
            }
            if (idx == -1 && !waited) continue;

            // ----- MOVE -----
            bool bumped = false;
            if (idx != -1) {
                if (room <= 4) keyCount[idx]++;
                int dir = mapping[idx];
                int nr = pr + dr[dir];
                int nc = pc + dc[dir];

                // Room 1 secret: the door hides in the wall BEHIND the start
                if (room == 1 && awake && nr == 3 && nc == 0) {
                    cout << "\nA door slides open in the wall BEHIND you...\n";
                    mainKeys++;
                    cout << "*** KEY " << mainKeys << " of 4 ***  (" << moves << " moves)\n";
                    ach[0] = true;
                    won = true;
                    playing = false;
                    continue;
                }

                if (map[nr][nc] == '#') {
                    bumped = true;
                    bumps++;
                    if (room == 4) {
                        cout << "BUMP! (" << bumps << ")  The screen lied to you.\n";
                        if (bumps == 8) cout << "Narrator: Your eyes lie. Your hands do not.\n";
                        if (bumps == 15) {
                            cout << "Narrator: Fine. One clear look.\n";
                            unmirror = 1;
                        }
                    } else {
                        cout << "BUMP!\n";
                    }
                } else {
                    pr = nr;
                    pc = nc;
                    moves++;
                    totalMoves++;
                    if (room <= 4 && steps < 1999) {
                        heat[pr][pc]++;
                        histR[steps] = pr;
                        histC[steps] = pc;
                        steps++;
                    }
                }
            }

            // ----- UPDATE: each room has its own rule -----
            if (room == 1) {
                if (map[pr][pc] == 'E') {
                    cout << "\nThe exit was only paint on a wall. The Guardian smiles.\n";
                    playing = false;
                } else {
                    if (!awake && pc >= 10) {
                        awake = true;
                        cout << "\nThe Guardian opens its eyes and blocks the exit. RUN!\n";
                    }
                    if (awake) {
                        if (gc > pc) gc--;
                        else if (gc < pc) gc++;
                        else if (gr > pr) gr--;
                        else if (gr < pr) gr++;
                    }
                    if (gr == pr && gc == pc) {
                        cout << "\nCAUGHT by the Guardian!\n";
                        playing = false;
                    }
                }
            } else if (room == 2) {
                t++;
                gr = patrol[t % 8];
                if (waited && moves == 0) {
                    waitStreak++;
                    if (waitStreak == 5 && roomDeaths == 0) {
                        asleep = true;
                        ach[1] = true;
                        secrets++;
                        cout << "\nThe guardian gets bored and falls asleep. (Patient One!)\n";
                    }
                } else {
                    waitStreak = 0;
                }
                if (!asleep && pc == 10 && pr == gr) {
                    cout << "\nThe hidden guardian was at row " << gr << " when the clock said " << t % 8 << ". CAUGHT!\n";
                    known[t % 8] = true;
                    known[(t + 1) % 8] = true;
                    known[(t + 2) % 8] = true;
                    playing = false;
                } else if (pc == 18) {
                    mainKeys++;
                    cout << "\nYou crossed the hall!\n*** KEY " << mainKeys << " of 4 ***\n";
                    won = true;
                    playing = false;
                }
            } else if (room == 4) {
                if (!bumped && idx != -1 && moves % 10 == 0) {
                    int temp = mapping[0];
                    for (int i = 0; i < 3; i++) mapping[i] = mapping[i + 1];
                    mapping[3] = temp;
                    cout << "\nThe world shifts...\n";
                }
                if (map[pr][pc] == 'K') {
                    mainKeys++;
                    cout << "\nYou found the key (it was where the mirror hid it).\n*** KEY " << mainKeys << " of 4 ***\n";
                    if (bumps < 5) ach[3] = true;
                    won = true;
                    playing = false;
                }
            } else if (room == 5) {
                if (ghR == pr && ghC == pc) {
                    cout << "\nThe ghost of your own past touches you. You died.\n";
                    playing = false;
                } else {
                    gi = gi + 2;
                    if (steps > 0) {
                        ghR = histR[gi % steps];
                        ghC = histC[gi % steps];
                    }
                    if (ghR == pr && ghC == pc) {
                        cout << "\nThe ghost of your own past touches you. You died.\n";
                        playing = false;
                    } else if (pr == er && pc == ec) {
                        cout << "\nYou stood where you had NEVER stood. A door opens.\n";
                        if (roomDeaths == 0) ach[4] = true;
                        won = true;
                        playing = false;
                    }
                }
            } else if (room == 6) {
                if (map[pr][pc] == 'K') {
                    cout << "\nYou escaped yourself.\n";
                    won = true;
                    playing = false;
                }
            }
        }

        // ---------- after the room ----------
        if (won) {
            if (room == 6) trueEnding = true;
            room++;
            roomDeaths = 0;
        } else {
            deaths++;
            roomDeaths++;
            cout << "\n(Back to the start of the room...)\n";
        }
    }

    // ============================================================
    //  THE NARRATOR'S ROOM (needs the TRUE ENDING + all 5 Black Keys)
    // ============================================================
    if (trueEnding) {
        int bc = 0;
        for (int i = 0; i < 5; i++)
            if (black[i]) bc++;
        if (bc == 5) {
            int total = 0, fav = 0;
            for (int i = 0; i < 4; i++) total = total + keyCount[i];
            for (int i = 1; i < 4; i++)
                if (keyCount[i] > keyCount[fav]) fav = i;
            cout << "\n\n=== THE NARRATOR'S ROOM ===\n\n";
            cout << "All five Black Keys turn. The last door opens.\n";
            cout << "Inside, there is no monster. Only a voice:\n\n";
            cout << "  I am the voice you heard.\n";
            cout << "  I never lied. I only repeated YOU.\n";
            if (total > 0)
                cout << "  You pressed " << keyName[fav] << " (" << dirName[fav] << ") " << keyCount[fav] * 100 / total
                     << "% of the time. So I said: the key is on the " << dirName[fav] << ".\n";
            if (deaths > 20) cout << "  You died " << deaths << " times and stayed. So I said: again?\n";
            else if (deaths > 5) cout << "  You died " << deaths << " times, but you came back.\n";
            else cout << "  You almost never died. I could not catch you.\n";
            cout << "  You were never in a prison.\n";
            cout << "  You were always the one holding the door.\n\n";
            cout << "Do you want to leave? (y / n / exit)\n> ";
            cin >> in;
            if (in == "y") cout << "\nThe door opens. You walk out into the light. THE END.\n";
            else if (in == "exit") cout << "\nThank you.\n\n(The screen goes black.)\n";
            else cout << "\nThen stay. I will build a new room from your footprints.\n";
        } else {
            cout << "\n*** THE END ***\n";
            cout << "...but a voice whispers: the REAL ending needs all 5 Black Keys. (Try the menu.)\n";
        }
    }

    // ============================================================
    //  RESULTS
    // ============================================================
    cout << "\n=============== RESULTS ===============\n";
    cout << "Keys: " << mainKeys << "/4   Deaths: " << deaths << "   Moves: " << totalMoves << "   Secrets: " << secrets << "\n";
    int score = 2000 - totalMoves * 2 - deaths * 50 + secrets * 200;
    if (score < 0) score = 0;
    cout << "Score: " << score << "\n";
    if (deaths <= 5 && totalMoves < 250) cout << "RANK: IMPOSSIBLE\n";
    else if (deaths <= 12) cout << "RANK: GOLD\n";
    else if (deaths <= 25) cout << "RANK: SILVER\n";
    else cout << "RANK: BRONZE\n";
    cout << "Achievements:\n";
    for (int i = 0; i < 8; i++) {
        if (ach[i]) cout << "  [X] " << achName[i] << "\n";
        else cout << "  [ ] ???\n";
    }
    cout << "\nThanks for playing THE LIAR'S LABYRINTH.\n";
    return 0;
}
