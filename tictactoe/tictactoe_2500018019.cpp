#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Player {
    string nama;
    int totalGames;
    int totalWins;
    int totalDraws;
    int totalLosses;
    int score;
};

char board[3][3];

void initBoard() {
    char c = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = c++;
        }
    }
}

void showBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << " " << board[i][j] << " ";
            if (j < 2) cout << "|";
        }
        if (i < 2) cout << "\n-----------\n";
    }
    cout << "\n\n";
}

bool checkWin(char mark) {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark)
            return true;

    for (int i = 0; i < 3; i++)
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)
            return true;

    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark)
        return true;
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)
        return true;

    return false;
}

bool isDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

void savePlayers(const vector<Player>& players) {
    ofstream file("players.txt");
    for (const auto& p : players) {
        file << p.nama << " " << p.totalGames << " " << p.totalWins << " "
             << p.totalDraws << " " << p.totalLosses << " " << p.score << endl;
    }
    file.close();
}

vector<Player> loadPlayers() {
    vector<Player> players;
    ifstream file("players.txt");
    Player p;
    while (file >> p.nama >> p.totalGames >> p.totalWins >> p.totalDraws >> p.totalLosses >> p.score) {
        players.push_back(p);
    }
    file.close();
    return players;
}

void leaderboard(const vector<Player>& players) {
    cout << "\n=== Leaderboard ===\n";
    for (const auto& p : players) {
        cout << p.nama << " | Score: " << p.score << " | Wins: " << p.totalWins
             << " | Draws: " << p.totalDraws << " | Losses: " << p.totalLosses << endl;
    }
}

void playGame(Player& p1, Player& p2) {
    initBoard();
    char turn = 'X';
    int move;

    while (true) {
        showBoard();
        cout << ((turn == 'X') ? p1.nama : p2.nama) << " (" << turn << ") pilih posisi: ";
        cin >> move;

        int row = (move - 1) / 3;
        int col = (move - 1) % 3;

        if (move < 1 || move > 9 || board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "Input tidak valid!\n";
            continue;
        }

        board[row][col] = turn;

        if (checkWin(turn)) {
            showBoard();
            cout << ((turn == 'X') ? p1.nama : p2.nama) << " menang!\n";
            p1.totalGames++; p2.totalGames++;
            if (turn == 'X') {
                p1.totalWins++; p1.score += 3;
                p2.totalLosses++;
            } else {
                p2.totalWins++; p2.score += 3;
                p1.totalLosses++;
            }
            break;
        }

        if (isDraw()) {
            showBoard();
            cout << "Permainan seri!\n";
            p1.totalGames++; p2.totalGames++;
            p1.totalDraws++; p2.totalDraws++;
            p1.score += 1; p2.score += 1;
            break;
        }

        turn = (turn == 'X') ? 'O' : 'X';
    }
}

int main() {
    vector<Player> players = loadPlayers();
    int menu;

    do {
        cout << "\n=== TIC TAC TOE ===\n";
        cout << "1. Player Baru\n";
        cout << "2. Main VS Player\n";
        cout << "3. Leaderboard\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu: ";
        cin >> menu;

        if (menu == 1) {
            Player p;
            cout << "Nama player: ";
            cin >> p.nama;
            p.totalGames = p.totalWins = p.totalDraws = p.totalLosses = p.score = 0;
            players.push_back(p);
            savePlayers(players);
        }
        else if (menu == 2) {
            if (players.size() < 2) {
                cout << "Minimal 2 player diperlukan!\n";
                continue;
            }
            int a, b;
            cout << "Pilih Player 1 index: "; cin >> a;
            cout << "Pilih Player 2 index: "; cin >> b;
            if (a >= 0 && b >= 0 && a < players.size() && b < players.size() && a != b) {
                playGame(players[a], players[b]);
                savePlayers(players);
            } else {
                cout << "Pilihan tidak valid!\n";
            }
        }
        else if (menu == 3) {
            leaderboard(players);
        }

    } while (menu != 4);

    return 0;
}
