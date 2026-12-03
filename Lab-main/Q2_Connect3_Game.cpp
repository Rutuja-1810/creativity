#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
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

    cout << "1 2 3 4\n\n";
}

// 3. Check winning condition
bool win(char p)
{
    int dr[] = {0, 1, 1, 1};
    int dc[] = {1, 0, 1, -1};

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            for (int k = 0; k < 4; k++)
            {
                int r = i + 2 * dr[k];
                int c = j + 2 * dc[k];

                if (r >= 0 && r < N &&
                    c >= 0 && c < N)
                {
                    if (board[i][j] == p &&
                        board[i+dr[k]][j+dc[k]] == p &&
                        board[r][c] == p)
                        return true;
                }
            }
        }
    }
    return false;
}

// 4. Check draw condition
bool isFull()
{
    for (int j = 0; j < N; j++)
        if (board[0][j] == '.')
            return false;

    return true;
}

// 5. Drop piece into column
int drop(int col, char p)
{
    for (int i = N - 1; i >= 0; i--)
    {
        if (board[i][col] == '.')
        {
            board[i][col] = p;
            return i;
        }
    }
    return -1;
}

// 6. Minimax with Alpha-Beta pruning
int minimax(bool isMax, int depth,
            int alpha, int beta)
{
    if (win('X')) return 100 - depth;
    if (win('O')) return depth - 100;
    if (isFull()) return 0;

    int best = isMax ? INT_MIN : INT_MAX;

    for (int col = 0; col < N; col++)
    {
        int row = drop(col, isMax ? 'X' : 'O');

        if (row == -1)
            continue;

        int score = minimax(!isMax, depth + 1,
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

// 7. Find best move for AI (MAX)
int bestMove()
{
    int best = INT_MIN;
    int move = -1;

    for (int col = 0; col < N; col++)
    {
        int row = drop(col, 'X');

        if (row == -1)
            continue;

        int score = minimax(false, 0,
                            INT_MIN, INT_MAX);

        board[row][col] = '.';

        if (score > best)
        {
            best = score;
            move = col;
        }
    }
    return move;
}

// 8. Main function
int main()
{
    memset(board, '.', sizeof(board));

    cout << "Human: O | AI: X\n";
    display();

    while (true)
    {
        int col;

        cout << "Enter column (1-4): ";
        if (!(cin >> col))
            return 0;

        col--;

        if (col < 0 || col >= N ||
            drop(col, 'O') == -1)
        {
            cout << "Invalid move!\n";
            continue;
        }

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

        int move = bestMove();
        drop(move, 'X');

        cout << "AI selected column: "
             << move + 1 << endl;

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