#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

using Grid = std::vector<std::vector<int>>;

const int ROWS = 20;
const int COLS = 40;

int countNeighbors(const Grid& grid, int r, int c) {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = (r + dr + ROWS) % ROWS;
            int nc = (c + dc + COLS) % COLS;
            count += grid[nr][nc];
        }
    }
    return count;
}

Grid nextGeneration(const Grid& grid) {
    Grid next(ROWS, std::vector<int>(COLS, 0));
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            int n = countNeighbors(grid, r, c);
            if (grid[r][c] == 1) {
                next[r][c] = (n == 2 || n == 3) ? 1 : 0;
            } else {
                next[r][c] = (n == 3) ? 1 : 0;
            }
        }
    }
    return next;
}

void printGrid(const Grid& grid, int generation) {
    cout << "\033[2J\033[H";
    cout << "Conway's Game of Life — Generation " << generation
              << " (Ctrl+C to stop)\n";
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            cout << (grid[r][c] ? "██" : "  ");
        }
        cout << '\n';
    }
    cout << flush;
}

int main() {
    Grid grid(ROWS, std::vector<int>(COLS, 0));
    grid[14][8] = 1;
    grid[14][9] = 1;
    grid[14][10] = 1;
    grid[15][7] = 1;
    grid[15][8] = 1;
    grid[15][9] = 1;

    int generation = 0;
    while (true) {
        printGrid(grid, generation++);
        grid = nextGeneration(grid);
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    return 0;
}
