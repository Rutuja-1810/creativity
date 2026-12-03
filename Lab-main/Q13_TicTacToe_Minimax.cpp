#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 3;
char board[N][N];

// 2. Display board
void display()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            cout << board[i][j] << " ";

        cout << endl;
    }

    cout << endl;
}

// 3. Check winning condition
bool win(char p)
{
    for (int i = 0; i < N; i++)
    {
        // Check rows
        if (board[i][0] == p &&
            board[i][1] == p &&
            board[i][2] == p)
            return true;

        // Check columns
        if (board[0][i] == p &&
            board[1][i] == p &&
            board[2][i] == p)
            return true;
    }

    // Check diagonals
    if (board[0][0] == p &&
        board[1][1] == p &&
        board[2][2] == p)
        return true;

    if (board[0][2] == p &&
        board[1][1] == p &&
        board[2][0] == p)
        return true;

    return false;
}

// 4. Check draw condition
bool isFull()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == '.')
                return false;
        }
    }

    return true;
}

// 5. Minimax with Alpha-Beta pruning
int minimax(bool isMax, int depth,
            int alpha, int beta)
{
    if (win('X')) return 100 - depth;
    if (win('O')) return depth - 100;
    if (isFull()) return 0;

    int best = isMax ? INT_MIN : INT_MAX;

    for (int pos = 0; pos < N*N; pos++)
    {
        int row = pos / N;
        int col = pos % N;

        if (board[row][col] != '.')
            continue;

        board[row][col] = isMax ? 'X' : 'O';

        int score = minimax(!isMax, depth+1,
                            alpha, beta);

        // Undo move
        board[row][col] = '.';

        if (isMax)
        {
            best = max(best, score);
            alpha = max(alpha, best);
        }
        else
        {
            best = min(best, score);
            beta = min(beta, best);
        }

        if (beta <= alpha)
            break;
    }

    return best;
}

// 6. Find best move for AI
pair<int, int> bestMove()
{
    int best = INT_MIN;
    pair<int, int> move = {-1, -1};

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == '.')
            {
                board[i][j] = 'X';

                int score = minimax(false, 0,
                                    INT_MIN, INT_MAX);

                board[i][j] = '.';

                if (score > best)
                {
                    best = score;
                    move = {i, j};
                }
            }
        }
    }

    return move;
}

// 7. Main function
int main()
{
    memset(board, '.', sizeof(board));

    cout << "Human: O | AI: X\n";
    display();

    while (true)
    {
        int row, col;

        cout << "Enter row and column (1-3): ";

        if (!(cin >> row >> col))
            return 0;

        row--;
        col--;

        if (row < 0 || row >= N ||
            col < 0 || col >= N ||
            board[row][col] != '.')
        {
            cout << "Invalid move!\n";
            continue;
        }

        board[row][col] = 'O';
        display();

        if (win('O'))
        {
            cout << "Human wins!\n";
            break;
        }

        if (isFull())
        {
            cout << "Draw!\n";
            break;
        }

        pair<int, int> move = bestMove();

        board[move.first][move.second] = 'X';

        cout << "AI Move:\n";
        display();

        if (win('X'))
        {
            cout << "AI wins!\n";
            break;
        }

        if (isFull())
        {
            cout << "Draw!\n";
            break;
        }
    }

    return 0;
}