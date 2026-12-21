#include <iostream>
#include <cctype>
#include <string>
#include <algorithm>
using namespace std;
bool isNumber(const string& str) {
    return !str.empty() && all_of(str.begin(), str.end(), ::isdigit);
}
int main(){
    char a;
    int b,c=5,d=5;
    cout  << "                   ********  Twist The Brain **********" << endl << endl;
    cout << "                  {Made By \033[1;33mSi\033[0mnan, \033[1;33mRa\033[0mheem and \033[1;33mH\033[0maider}    " << endl;
    for(int i=5 ; i>0; i--){
        for(int j=i; j>0; j--){
            cout << "#" << " ";

        }
        cout << "                                                     # # # # #" << endl;
    }
    cout << endl;
    cout << "                     \033[1;33mSiRaH\033[0m                                  " << endl << endl << endl;


    cout << "Solve.   Get four keys total, one key  after each solve.   Sum Them UP. And WIN Candy" << endl << endl;


cout << "==================================================================================================" << endl;
cout << "So lets start the Game." << endl << endl;
cout << "1)  Play" << "              2)  Quit                        "<< endl << endl;
cout << "> ";
cin >>a;
switch(a){
    case '1':{
        cout << "===============================================================================================================" << endl << endl;
        cout << "_________________________________________________Room 0: Complete Y   ___________________________________________" << endl << endl;
        cout << "Is 2+2=4  (y or n)" << endl;
        while(true){
        string y;
        cout << "> ";
        cin >> y;
        if(y=="y" || y== "Y"){
            cout << "WHY? try again" << endl;
        }
        else if(y=="yes" || y=="YES" || y=="Yes"){
            cout << "solved nice thinking of y and yes" << endl;
            break;
        }
        else{
            cout << "Try Again" << endl;
        }
        }
    cout << "====================================================================================================" << endl;
        cout << "-------------------Room 1:   Fake  _____________________________" << endl << endl;
        cout << "_________Can You Find the Zero in R0W AND COLOUM____________" << endl;
        int arr[5][5]{
            {1,1,1,1,1},
            {1,1,1,1,1},
            {1,1,1,1,1},
            {1,1,1,0,1},
            {1,1,1,1,1}
        };
        for (int i=0; i<5; i++){
            for(int j=0; j<5; j++){
                cout << arr[i][j] << " ";
            }
            cout << endl;
        }
        char a;
        cout << "Is zero is in row and coloum : (y or n)" << endl;
        cout << "> ";
        cin >>a;
        if (a=='y' || a=='Y') {
            cout << "Where tell the corrdinates like 1,2  or 3,1 or word: " << endl;
           while(true){
            string b;
            cout << "> ";
            cin >> b;
            if(b =="3,3"){
                cout << "you found the wrong zero try again" << endl;
            }
            else if(b=="row" || b=="ROW" || b=="Row" || b=="ROw" || b=="rOw" || b=="rOW" ){
                cout << "W0W NICE CATCH, yes haha you saw it again in wow" << endl;
                break;
            }
            else{
                cout << "No, try again and check the corrdinate line" << endl;
            }
           }
        }
         else if(a=='n' || a=='N'){
            cout << "Then Where it is : ? " << endl;
            cout << "> ";
            string a;
            cin >> a;
             if(a=="row" || a=="ROW" || a=="Row" || a=="ROw" || a=="rOw" || a=="rOW" ){
                cout << "W0W NICE CATCH, yes haha you saw it again in wow" << endl << endl << endl;
            }
             else{
                 cout << "You don,t know actually" << endl;
             }
         }
    cout << "==================================================================================================" << endl << endl;

    cout << "____________________Room 2: Password Trap _____________________" << endl << endl;
    cout << "Hey , It,s a fake trap . What is the Password ? (hint: ""Connect two things"")" << endl;
    while(true){
        string b;
        cout << "> " ;
        cin >> b;
    if(b=="fake" || b=="Fake" || b== "FAKE"){
        cout << "You are genius with a good logical skills" << endl << endl;
        break;

    }
    else if(b=="trap" || b=="Trap"){
        cout << "Nice , One thing found try find second thing" << endl;
    }
    else if(b=="what" || b=="What"){
        cout << "Nice , Second thing found try connect" << endl;
    }
    else{
        cout << "Wrong try hint" << endl;
    }
    }
    cout << "==============================================================================================" << endl;

    cout << " _____________________________________Room 3: Stand Still ____________________________________" << endl;
    cout << "Sinan:  Task 1: There is a boy can you escape move \033[1;33mW\033[0m for up , \033[1;33mS\033[0m for down, \033[1;33mA\033[0m for left and \033[1;33mD\033[0m for right " << endl;
    const int rows = 13, cols = 13;


    // 13x13 grid: player at (6, 6) has 5 '.' tiles + 1 wall tile = 6 steps to every wall
    string arr2[rows][cols] = {
        {"#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", ".", "#"},
        {"#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#", "#"}
    };

    int startRow = 6, startCol = 6;
    int pRow = startRow, pCol = startCol;
    int steps = 0;

    arr2[pRow][pCol] = "𐀪";

    cout << "One wall is fake. You have 6 steps to reach it..." << endl;
    cout << "Hint : (one of the five wall is fake..." << endl;

    // Initial print
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << arr2[i][j];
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

        if (move == 'w' || move == 's' || move == 'a' || move == 'd') {
            steps++;

            if (arr2[row1][col1] != "#") {
                arr2[pRow][pCol] = ".";
                pRow = row1;
                pCol = col1;
                arr2[pRow][pCol] = "𐀪";
            }

            // Check after 6 steps
            if (steps == 6) {
                if (pRow == startRow && pCol == startCol) {
                    cout << "W0w you got the logic nice."<< endl;
                    break;
                } else {
                    cout << "Wrong wall, Play game again" << endl;
                    arr2[pRow][pCol] = ".";
                    pRow = startRow;
                    pCol = startCol;
                    arr2[pRow][pCol] = "𐀪";
                    steps = 0;
                    break;
                }
            }
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << arr2[i][j];
            }
            cout << endl;
        }
        cout << "Steps used: " << steps << "/6" << endl;
    }

    cout << "===============================================================================================================" << endl << endl;

    cout << "__________________________________________Room 5 : Missing______________________________________________________" << endl << endl;
    cout << "What is  missing: 1,24,45,67,7 ?  (hint : woohoo i reached the last room or really)" << endl;
    while(true){
    string mis;
    cout << "> ";
    cin >> mis;
    if(mis=="1" || mis=="24" || mis=="45" || mis=="67" || mis=="7"){
        cout << "They are not missing it is present";
    }
    else if(mis=="4"){
        cout << "Smart Solver you saw that But Room 4 is a secret Room Can you find that." << endl;
        break;
    }
    else{
        cout << "No! " << endl;
    }
    }
    break;
}
    case '2':
        cout << "Ok, Quiting... Press 1" << endl;
        int tr;
        cout << "> ";
        cin>>tr;
        if(tr==1){
            break;
        }
        int ask;
        cout << "> ";
        cin >>ask;
        if(ask==2){
            cout << "I Quitied why are you still here ? " << endl;
        }
        int askagain;
        cout << "> ";
        cin >> askagain;
        if(askagain==2){
            cout << "Oh you heared from sinan about secret room so that why you are here ? " << endl << endl;
            cout << " ____________________OK you got the secret Room___________________________" << endl;

        }
        cout << "_________________Room 4 : The Mentalist_______________" << endl;
        cout << "You have three numbers 1,2,3. If a number you pick 3 times that i can,t predict you Win" << endl;
        cout << "(hint: Don,t take it personally)" << endl;
        int wrongCount = 0;
        while (true) {
            string pre;
            cout << "> ";
            cin >> pre;
            if (pre == "1" || pre == "2" || pre == "3") {
                cout << "I predicted that try again." << endl;
            }
            else if (isNumber(pre)) {
                wrongCount++;
                if (wrongCount == 1) {
                    cout << "Wrong pick b/w 1,2,3" << endl;
                } else if (wrongCount == 2) {
                    cout << "Wrong Again pick b/w 1,2,3" << endl;
                }
                else if (wrongCount == 3) {
                    cout << "Still Wrong please pick b/w 1,2,3" << endl;
                }
                else {
                    cout << "Solved! You got that 'wrong' means I was wrong, not you!" << endl;
                    break;
                }
            }
            else {
                cout << "wrong" << endl;
            }
        }

}
}
