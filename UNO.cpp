#include <conio.h>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <windows.h>
using namespace std;

const int BLACK = 0;
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int MAGENTA = 5;
const int YELLOW = 6;
const int WHITE = 7;
int drawn = 0;

void handleSpecialCard(int specialCardType);
void penealty(int deck[][15], int p[], int cards);
int color(int num);
void removeCard(int player_1[108], int player_2[108], int current_player, int playerCard);
void clearScreen();
void drawcard(int deck[8][15], int player_1[108], int player_2[108], int current_player);
void setColor(int textColor, int bgColor);
void my_helper(int deck[8][15]);
void shuffleDeck(int deck[8][15]);
void dealCards(int player_1, int player_2, int deck[8][15]);
void initializeDeck(int deck[][15]);
void dealCards(int player_1[108], int player_2[108], int deck[8][15]);
void my_helper(int p[108]);
void saveLoadGameResult(int, int);
void saved_results();
int picking_topcard(int deck[][15]);
int process_option(int option, int player_1[], int player_2[], int current_player);
bool isValidPlay(int playerCard, int topCard);
void UpdateDiscardPile(int topCard);
void printBoard(int p[]);
void playTurn(int &current_player);
bool callUno(int p[108]);
int winner(int player_1[], int player_2[]);
void previous_results(int &player1, int &player2);

string uno[5] = {" ------- ", " -     - ", " -  U  - ", " -     - ", " ------- "};
string cards[15][5] = {{" ------- ", " -     - ", " -  0  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  1  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  2  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  3  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  4  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  5  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  6  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  7  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  8  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  9  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  SK - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  R  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  +2 - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  W  - ", " -     - ", " ------- "},
                       {" ------- ", " -     - ", " -  +4 - ", " -     - ", " ------- "}};

int main() {
    srand(time(0));
    int deck[8][15];
    int player_1[108];
    int player_2[108];
    for (int i = 0; i < 108; i++) {
        player_1[i] = -1;
        player_2[i] = -1;
    }
    int current_player = 1;

    initializeDeck(deck);

    shuffleDeck(deck);

    dealCards(player_1, player_2, deck);

    int topCard = picking_topcard(deck);
    int playerCard = -1;

    cout << "__Start(1)" << endl;
    cout << "__Result(2)" << endl;
    cout << "__Exit(3)" << endl;
    int check;
    cin >> check;

    while (check < 1 || check > 3) {
        cout << "__Start(1)" << endl;
        cout << "__Result(2)" << endl;
        cout << "__Exit(3)" << endl;
        cin >> check;
    }

    while (check == 1) {
        clearScreen();
        cout << "Player 1 card : " << endl;
        cout << endl << endl;
        printBoard(player_1);

        cout << endl << endl;
        UpdateDiscardPile(topCard);
        cout << endl << endl;
        cout << "Player 2 card : " << endl;
        printBoard(player_2);

        if (winner(player_1, player_2) != -1) {
            cout << " ==== Player " << winner(player_1, player_2) << " is the winner ====\n";

            int Total_player_1_win, Total_player_2_win;
            previous_results(Total_player_1_win, Total_player_2_win);
            if (winner(player_1, player_2) == 1)
                Total_player_1_win += 1;
            else if (winner(player_1, player_2) == 2)
                Total_player_2_win += 1;
            saveLoadGameResult(Total_player_1_win, Total_player_2_win);
            saved_results();
            cout << " -- Press anything to go to Menu --";
            getch();
            clearScreen();
            main();
        }

        cout << endl;
        int option;
    again:
        cout << "Player " << current_player << " turn : " << endl;
        cout << "Enter the option from above u want to play 0.1.2.3.4... (-1 to draw)= ";
        cin >> option;
        while (option < -1) {
            cout << "Player " << current_player << " turn : " << endl;
            cout << "Enter the option from above u want to play 0.1.2.3.4... (-1 to draw)= ";
            cin >> option;
        }

        if (option == -1) {
            clearScreen();
            drawcard(deck, player_1, player_2, current_player);
            drawn = 1;
            cout << "Player 1 card : " << endl;
            printBoard(player_1);
            cout << endl;
            UpdateDiscardPile(topCard);
            cout << "Player 2 card : " << endl;
            printBoard(player_2);
            cout << "Player " << current_player << " turn : " << endl;
            cout << "Enter the option from above u want to play 0.1.2.3.4... (-1 to pass)= ";
            cin >> option;
            while (option < -1) {
            rever:
                cout << "Enter the option from above u want to play 0.1.2.3.4... (-1 to pass)= ";
                cin >> option;
            }
        }

        if (option == -1) {
            playTurn(current_player);
        }

        if (option != -1) {
            playerCard = process_option(option, player_1, player_2, current_player);

            if (isValidPlay(playerCard, topCard)) {
                topCard = playerCard;

                if (0 <= playerCard % 100 && playerCard % 100 <= 9) {
                    removeCard(player_1, player_2, current_player, playerCard);
                    playTurn(current_player);
                } else if (10 <= playerCard % 100 && playerCard % 100 <= 14) {
                    if (playerCard % 100 == 10 || playerCard % 100 == 11) {
                        removeCard(player_1, player_2, current_player, playerCard);
                    } else if (playerCard % 100 == 12) {
                        if (current_player == 1)
                            penealty(deck, player_2, 2);
                        else if (current_player == 2)
                            penealty(deck, player_1, 2);

                        removeCard(player_1, player_2, current_player, playerCard);
                    } else if (playerCard % 100 == 13) {
                        int colour;
                        handleSpecialCard(13);
                        cin >> colour;

                        topCard = 15;
                        topCard += colour * 100;

                        removeCard(player_1, player_2, current_player, playerCard);
                        playTurn(current_player);
                    } else if (playerCard % 100 == 14) {
                        int colour;
                        handleSpecialCard(14);
                        cin >> colour;

                        topCard = 15;
                        topCard += colour * 100;

                        if (current_player == 1)
                            penealty(deck, player_2, 4);
                        else if (current_player == 2)
                            penealty(deck, player_1, 4);

                        removeCard(player_1, player_2, current_player, playerCard);
                        playTurn(current_player);
                    }
                }
            } else {
                if (drawn == 0) {
                    cout << "Invalid" << endl;
                    goto again;
                } else {
                    drawn = 0;
                    goto rever;
                }
            }

            if (topCard % 100 != 12) {
                if (current_player == 1) {
                    if (callUno(player_2) == 1) {
                        cout << "====UNO(1/0)=====" << endl;
                        int unoo;
                        cin >> unoo;
                        if (unoo == 0) {
                            penealty(deck, player_2, 2);
                        }
                    }
                } else {
                    if (callUno(player_1) == 1) {
                        cout << "====UNO(1/0)=====" << endl;
                        int unoo;
                        cin >> unoo;
                        if (unoo == 0) {
                            penealty(deck, player_1, 2);
                        }
                    }
                }
            } else {
                if (current_player == 1) {
                    if (callUno(player_1) == 1) {
                        cout << "====UNO(1/0)=====" << endl;
                        int unoo;
                        cin >> unoo;
                        if (unoo == 0) {
                            penealty(deck, player_1, 2);
                        }
                    }
                } else {
                    if (callUno(player_2) == 1) {
                        cout << "====UNO(1/0)=====" << endl;
                        int unoo;
                        cin >> unoo;
                        if (unoo == 0) {
                            penealty(deck, player_2, 2);
                        }
                    }
                }
            }
        }
    }
    if (check == 2) {
        saved_results();
        cout << " -- Press anything to go to Menu --";
        getch();
        clearScreen();
        main();
    }
    if (check == 3) {
        cout << "Thank You!" << endl;
        exit(0);
    }
    return 0;
}

int winner(int player_1[], int player_2[]) {
    int count1 = 0;
    for (int i = 0; i < 108; i++) {
        if (player_1[i] != -1)
            count1++;
        else if (player_1[i] == -1)
            break;
    }

    int count2 = 0;
    for (int i = 0; i < 108; i++) {
        if (player_2[i] != -1)
            count2++;
        else if (player_2[i] == -1)
            break;
    }

    if (count1 == 0)
        return 1;
    else if (count2 == 0)
        return 2;

    return -1;
}

int color(int num) {
    if (num % 100 == 13 || num % 100 == 14)
        return BLACK;
    else if (num / 100 == 1)
        return BLUE;
    else if (num / 100 == 2)
        return GREEN;
    else if (num / 100 == 3)
        return RED;
    else if (num / 100 == 4)
        return YELLOW;
    return -1;
}

void printBoard(int p[]) {
    int count = 0;
    for (int i = 0; i < 108; i++) {
        if (p[i] != -1)
            count++;
        else if (p[i] == -1)
            break;
    }

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < count; j++) {
            cout << " ";
            setColor(WHITE, color(p[j]));
            if (i == 1 || i == 3)
                cout << " -     - ";
            else if (i == 0 || i == 4)
                cout << " ------- ";
            else if (i == 2) {
                cout << cards[p[j] % 100][i];
            }
            setColor(WHITE, BLACK);
        }
        cout << endl;
    }
}

void shuffleDeck(int deck[8][15]) {
    for (int i = 20; i > 0; i--) {
        int player_1_a = rand() % 8, player_1_b = rand() % 15, player_2_a = rand() % 8, player_2_b = rand() % 15;
        int temp = deck[player_1_a][player_1_b];
        deck[player_1_a][player_1_b] = deck[player_2_a][player_2_b];
        deck[player_2_a][player_2_b] = temp;
    }
}

void my_helper(int deck[8][15]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 15; j++) {
            cout << setw(5) << deck[i][j] << " ";
        }
        cout << endl;
    }
}

void my_helper(int p[108]) {
    for (int i = 0; i < 108; i++) {
        if (p[i] != -1)
            cout << setw(5) << p[i] << " ";
        else
            break;
    }
    cout << endl;
}

void initializeDeck(int deck[][15]) {
    float line = 1;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 15; j++) {
            if (i % 2 == 0) {
                deck[i][j] = int(line) * 100 + j;
            } else {
                if (j == 0 || j == 14 || j == 13) {
                    deck[i][j] = -1;
                } else {
                    deck[i][j] = int(line) * 100 + j;
                }
            }
        }

        line += 0.50;
    }
}

void dealCards(int player_1[108], int player_2[108], int deck[8][15]) {
    for (int i = 0; i < 7; i++) {
        int position_A = rand() % 8, position_B = rand() % 15;
        while (deck[position_A][position_B] == -1) {
            position_A = rand() % 8, position_B = rand() % 15;
        }
        player_1[i] = deck[position_A][position_B];
        deck[position_A][position_B] = -1;
    }
    for (int i = 0; i < 7; i++) {
        int position_A = rand() % 8, position_B = rand() % 15;
        while (deck[position_A][position_B] == -1) {
            position_A = rand() % 8, position_B = rand() % 15;
        }
        player_2[i] = deck[position_A][position_B];
        deck[position_A][position_B] = -1;
    }
}

int picking_topcard(int deck[][15]) {
    srand(time(0));
    int ri = rand() % 8;
    int rj = rand() % 15;
    while (deck[ri][rj] == -1) {
        ri = rand() % 8;
        rj = rand() % 15;
    }
    int ans = deck[ri][rj];
    deck[ri][rj] = -1;
    return ans;
}

bool callUno(int p[108]) {
    if (p[1] == -1) {
        return 1;
    }

    return 0;
}

int process_option(int option, int player_1[], int player_2[], int current_player) {
    if (current_player == 1)
        return player_1[option];

    if (current_player == 2)
        return player_2[option];

    return -1;
}

bool isValidPlay(int playerCard, int topCard) {
    if (playerCard % 100 == 13 || playerCard % 100 == 14) {
        return true;
    }
    if (topCard / 100 == playerCard / 100) {
        return true;
    }
    if (topCard % 100 == playerCard % 100) {
        return true;
    }

    return false;
}

void UpdateDiscardPile(int topCard) {
    int color = 0;
    int card = topCard % 100;
    if (topCard % 100 != 13 && topCard % 100 != 14) {
        if (topCard / 100 == 1)
            color = 1;
        if (topCard / 100 == 2)
            color = 2;
        if (topCard / 100 == 3)
            color = 4;
        if (topCard / 100 == 4)
            color = 6;
    }
    for (int line = 0; line < 5; ++line) {
        setColor(0, 7);
        cout << uno[line];
        setColor(WHITE, BLACK);
        cout << " ";
        setColor(WHITE, color);
        if (card != 15)
            cout << cards[card][line];
        if (card == 15)
            cout << "         ";
        setColor(WHITE, BLACK);
        cout << " ";
        setColor(WHITE, BLACK);
        cout << endl;
    }
}

void saveLoadGameResult(int player1, int player2) {
    ofstream result("saved_game_result.txt", ios::trunc);
    result << "1 wins = " + to_string(player1) << endl;
    result << "2 wins = " + to_string(player2) << endl;
    result.close();
}

void previous_results(int &player1, int &player2) {
    player1 = 0;
    player2 = 0;

    ifstream in("saved_game_result.txt");
    if (!in) {
        cout << "No previous results found. Starting fresh!" << endl;
        return;
    }

    string line;
    bool foundPlayer1 = false, foundPlayer2 = false;

    while (getline(in, line)) {
        if (line.rfind("1 wins =", 0) == 0) {
            player1 = stoi(line.substr(9));
            foundPlayer1 = true;
        } else if (line.rfind("2 wins =", 0) == 0) {
            player2 = stoi(line.substr(9));
            foundPlayer2 = true;
        }
    }

    if (!foundPlayer1 && !foundPlayer2) {
        cout << "File is empty or no valid data. Starting fresh!" << endl;
    }
}

void saved_results() {
    ifstream result("saved_game_result.txt");
    string sentence;
    while (getline(result, sentence)) {
        cout << sentence << endl;
    }
    result.close();
}

void setColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}
void clearScreen() {
    system("CLS");
}

void drawcard(int deck[8][15], int player_1[108], int player_2[108], int current_player) {
    int position_A = rand() % 8, position_B = rand() % 15;
    while (deck[position_A][position_B] == -1) {
        position_A = rand() % 8, position_B = rand() % 15;
    }
    int count = -1;
    if (current_player == 1) {
        for (int i = 0; i < 108; i++) {
            if (player_1[i] != -1)
                count++;
            else
                break;
        }
        player_1[count + 1] = deck[position_A][position_B];
    } else {
        for (int i = 0; i < 108; i++) {
            if (player_2[i] != -1)
                count++;
            else
                break;
        }
        player_2[count + 1] = deck[position_A][position_B];
    }
    deck[position_A][position_B] = -1;
}

void playTurn(int &current_player) {
    if (current_player == 1)
        current_player = 2;
    else {
        current_player = 1;
    }
}

void removeCard(int player_1[], int player_2[], int current_player, int playerCard) {
    int count = 0;
    if (current_player == 1) {
        for (int i = 0; i < 108; i++) {
            if (player_1[i] != -1)
                count++;
            else if (player_1[i] == -1)
                break;
        }

        for (int i = 0; i < count; i++) {
            if (player_1[i] == playerCard) {
                player_1[i] = -1;
                break;
            }
        }

        for (int i = 0; i < count; i++) {
            if (player_1[i] == -1) {
                int temp = player_1[i];
                player_1[i] = player_1[i + 1];
                player_1[i + 1] = temp;
            }
        }
    }
    if (current_player == 2) {
        for (int i = 0; i < 108; i++) {
            if (player_2[i] != -1)
                count++;
            else if (player_2[i] == -1)
                break;
        }

        for (int i = 0; i < count; i++) {
            if (player_2[i] == playerCard) {
                player_2[i] = -1;
                break;
            }
        }

        for (int i = 0; i < count; i++) {
            if (player_2[i] == -1) {
                int temp = player_2[i];
                player_2[i] = player_2[i + 1];
                player_2[i + 1] = temp;
            }
        }
    }
}

void penealty(int deck[][15], int p[], int cards) {
    for (int k = 0; k < cards; k++) {
        int count = 0;
        for (int i = 0; i < 108; i++) {
            if (p[i] != -1)
                count++;
            else if (p[i] == -1)
                break;
        }

        srand(time(0));
        int ri = rand() % 8;
        int rj = rand() % 15;
        while (deck[ri][rj] == -1) {
            ri = rand() % 8;
            rj = rand() % 15;
        }

        p[count] = deck[ri][rj];
        deck[ri][rj] = -1;
        count++;
    }
}

void handleSpecialCard(int specialCardType) {
    cout << " Enter color (1.BLUE 2.GREEN 3.RED 4.YELLOW ): ";
}