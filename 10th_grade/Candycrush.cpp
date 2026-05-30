#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum Colour
{
    RED,
    GREEN,
    BLUE,
    BOMB,
    ARROW,
    EMPTY
};

class Cell
{
public:
    Colour colour;
    int x;
    int y;

    Cell()
    {
        colour = EMPTY;
        x = -1;
        y = -1;
    }

    Cell(int x, int y)
    {
        colour = static_cast<Colour>(rand() % 5);
        this->x = x;
        this->y = y;
    }

    Cell(Colour colour, int x, int y)
    {
        this->colour = colour;
        this->x = x;
        this->y = y;
    }

    virtual ~Cell() = default;

    virtual void onSwap(class Game &game)
    {
    }

    char getSymbol() const
    {
        switch (colour)
        {
        case RED:
            return 'R';
        case GREEN:
            return 'G';
        case BLUE:
            return 'B';
        case BOMB:
            return '*';
        case ARROW:
            return '>';
        default:
            return '.';
        }
    }
};

class BombCell : public Cell
{
public:
    BombCell(int x, int y) : Cell(BOMB, x, y) {}

    void onSwap(class Game &game) override;
};

class ArrowCell : public Cell
{
public:
    ArrowCell(int x, int y) : Cell(ARROW, x, y) {}

    void onSwap(class Game &game) override;
};

class Game
{
public:
    Cell *grid[10][10];

    Game()
    {
        srand(time(0));
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                int type = rand() % 20;
                if (type == 18)
                    grid[i][j] = new BombCell(i, j);
                else if (type == 19)
                    grid[i][j] = new ArrowCell(i, j);
                else
                    grid[i][j] = new Cell(i, j);
            }
        }
    }

    ~Game()
    {
        for (int i = 0; i < 10; i++)
            for (int j = 0; j < 10; j++)
                delete grid[i][j];
    }

    void printGrid()
    {
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                cout << grid[i][j]->getSymbol() << " ";
            }
            cout << endl;
        }
    }

    bool checkMatches()
    {
        bool toDelete[10][10] = {false};
        bool anyMatch = false;

        for (int i = 0; i < 10; i++)
        {
            int count = 1;
            for (int j = 1; j <= 10; j++)
            {
                if (j < 10 && grid[i][j]->colour == grid[i][j - 1]->colour && grid[i][j]->colour != EMPTY)
                {
                    count++;
                }
                else
                {
                    if (count >= 3)
                    {
                        anyMatch = true;
                        for (int k = j - count; k < j; k++)
                            toDelete[i][k] = true;
                    }
                    count = 1;
                }
            }
        }

        for (int j = 0; j < 10; j++)
        {
            int count = 1;
            for (int i = 1; i <= 10; i++)
            {
                if (i < 10 && grid[i][j]->colour == grid[i - 1][j]->colour && grid[i][j]->colour != EMPTY)
                {
                    count++;
                }
                else
                {
                    if (count >= 3)
                    {
                        anyMatch = true;
                        for (int k = i - count; k < i; k++)
                            toDelete[k][j] = true;
                    }
                    count = 1;
                }
            }
        }

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if (toDelete[i][j])
                {
                    delete grid[i][j];
                    int type = rand() % 20;
                    if (type == 18)
                        grid[i][j] = new BombCell(i, j);
                    else if (type == 19)
                        grid[i][j] = new ArrowCell(i, j);
                    else
                        grid[i][j] = new Cell(i, j);
                }
            }
        }

        return anyMatch;
    }

    void swapCells(int x1, int y1, int x2, int y2)
    {
        if (x1 < 0 || x1 >= 10 || y1 < 0 || y1 >= 10 ||
            x2 < 0 || x2 >= 10 || y2 < 0 || y2 >= 10)
        {
            cout << "Invalid coordinates!\n";
            return;
        }

        swap(grid[x1][y1], grid[x2][y2]);

        grid[x1][y1]->x = x1;
        grid[x1][y1]->y = y1;
        grid[x2][y2]->x = x2;
        grid[x2][y2]->y = y2;

        grid[x1][y1]->onSwap(*this);
        grid[x2][y2]->onSwap(*this);
    }

    void playTurn()
    {
        printGrid();
        int x1, y1, x2, y2;
        cout << "\nEnter first cell (x y): ";
        cin >> x1 >> y1;
        cout << "Enter second cell (x y): ";
        cin >> x2 >> y2;

        swapCells(x1, y1, x2, y2);

        cout << "\nAfter swap:\n";
        printGrid();

        while (checkMatches())
        {
            cout << "\nMatch found!\n";
            printGrid();
        }

        cout << "\nNo more matches.\n";
    }
};

void BombCell::onSwap(Game &game)
{
    cout << "Bomb exploded at (" << x << ", " << y << ")!\n";
    for (int i = x - 1; i <= x + 1; i++)
    {
        for (int j = y - 1; j <= y + 1; j++)
        {
            if (i >= 0 && i < 10 && j >= 0 && j < 10)
            {
                delete game.grid[i][j];
                game.grid[i][j] = new Cell(i, j);
                game.grid[i][j]->colour = EMPTY;
            }
        }
    }
}

void ArrowCell::onSwap(Game &game)
{
    cout << "Arrow cleared two random cells!\n";
    for (int k = 0; k < 2; k++)
    {
        int rx = rand() % 10;
        int ry = rand() % 10;
        delete game.grid[rx][ry];
        game.grid[rx][ry] = new Cell(rx, ry);
        game.grid[rx][ry]->colour = EMPTY;
    }
}

int main()
{
    Game game;

    while (true)
    {
        game.playTurn();
        char cont;
        cout << "\nContinue? (y/n): ";
        cin >> cont;
        if (cont == 'n' || cont == 'N')
            break;
    }

    return 0;
}
