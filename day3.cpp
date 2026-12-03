#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <set>

using namespace std;

int count_sqaures_task1(vector<string>& grid)
{
    int count = 0;
    int rows = grid.size();
    int cols = grid[0].size();

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (grid[r][c] != '#')
            {
                continue;
            }

            for (int mv = 1; r+mv < rows && c+mv < cols; mv++)
            {
                if (grid[r+mv][c+mv] != '#')
                {
                    continue;
                }
                
                if (grid[r][c+mv] == '#' && grid[r+mv][c] == '#' && grid[r+mv][c+mv] == '#')
                {
                    count++;
                }
            }
        }
    }

    return count;
}

int count_rotated_task2(vector<string>& grid)
{
    int rows = grid.size();
    int cols = grid[0].size();
    set<vector<pair<int, int>>> squares;

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (grid[r][c] != '#')
            {
                continue;
            }

            for (int vertical = -rows; vertical <= rows; vertical++)
            {
                for (int horizontal = -cols; horizontal <= cols; horizontal++)
                {
                    int r2 = r + vertical;
                    int c2 = c + horizontal;
                    int r3 = r + horizontal;
                    int c3 = c - vertical;
                    int r4 = r + vertical + horizontal;
                    int c4 = c + horizontal - vertical;

                    if (r2 < 0 || r2 >= rows || 
                        r3 < 0 || r3 >= rows ||
                        r4 < 0 || r4 >= rows ||
                        c2 < 0 || c2 >= cols ||  
                        c3 < 0 || c3 >= cols ||  
                        c4 < 0 || c4 >= cols 
                    )
                        continue;

                    if (horizontal == 0 && vertical == 0)
                        // same coordinate for all 4 vertexes, do not count 
                        continue;
                    

                    if (grid[r2][c2] == '#' && grid[r3][c3] == '#' && grid[r4][c4] == '#')
                    {
                        vector<pair<int, int>> square = {
                            {r, c},
                            {r2, c2},
                            {r3, c3},
                            {r4, c4}
                        };

                        sort(square.begin(), square.end());

                        squares.insert(square);
                    }
                }
            }
        }
    }

    return squares.size();
}

int main() {
    ifstream file("input_day3.txt");
    vector<string> grid;
    string line;

    while(getline(file, line))
    {
        grid.push_back(line);
    }
    cout << count_sqaures_task1(grid) << endl;
    cout << count_rotated_task2(grid) << endl;
}