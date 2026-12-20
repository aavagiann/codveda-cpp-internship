#include <array>
#include <iostream>
#include <vector>

void printBoard(const std::array<std::array<char, 3>, 3>& board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << ' ' << board[i][j];
            if (j < 2) {
                std::cout << " |";
            }
        }
        if (i < 2) {
            std::cout << "\n-----------\n";
        }
        else {
            std::cout << '\n';
        }
    }
}

bool hasWon(const std::vector<int>& moves) {
    static const std::array<std::array<int, 3>, 8> lines = { {
        {{0, 1, 2}}, {{3, 4, 5}}, {{6, 7, 8}},
        {{0, 3, 6}}, {{1, 4, 7}}, {{2, 5, 8}},
        {{0, 4, 8}}, {{2, 4, 6}}
    } };

    for (const auto& line : lines) {
        bool m0 = false;
        bool m1 = false;
        bool m2 = false;
        for (int cell : moves) {
            if (cell == line[0]) m0 = true;
            if (cell == line[1]) m1 = true;
            if (cell == line[2]) m2 = true;
        }
        if (m0 && m1 && m2) {
            return true;
        }
    }
    return false;
}

int readMove(const std::array<std::array<char, 3>, 3>& board, char mark) {
    int choice = 0;
    while (true) {
        std::cout << "Player (" << mark << ") --> ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        int idx = choice - 1;
        if (idx >= 0 && idx < 9) {
            int r = idx / 3;
            int c = idx % 3;
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                return idx;
            }
        }
        std::cout << "Invalid or occupied cell.\n";
    }
}

int main() {
    std::array<std::array<char, 3>, 3> board{};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = static_cast<char>('1' + i * 3 + j);
        }
    }

    std::vector<int> pl1;
    std::vector<int> pl2;

    printBoard(board);

    for (int turn = 0; turn < 9; turn++) {
        if (turn % 2 == 0) {
            int idx = readMove(board, 'X');
            pl1.push_back(idx);
            board[idx / 3][idx % 3] = 'X';
            printBoard(board);
            if (hasWon(pl1)) {
                std::cout << "Player 1 (X) wins!\n";
                return 0;
            }
        }
        else {
            int idx = readMove(board, 'O');
            pl2.push_back(idx);
            board[idx / 3][idx % 3] = 'O';
            printBoard(board);
            if (hasWon(pl2)) {
                std::cout << "Player 2 (O) wins!\n";
                return 0;
            }
        }
    }

    std::cout << "Draw!\n";
    return 0;
}
