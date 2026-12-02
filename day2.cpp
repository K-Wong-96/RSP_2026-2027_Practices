#include <string>
#include <unordered_map>
#include <iostream>
#include <fstream>

using namespace std;

int part_1(string& str)
{
    unordered_map<char, int> colours {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };
    int count = 0;
    int curr_pos = 0;
    int next_pos = 0;

    for (auto& c : str) 
    {
        next_pos = colours[c];
        if (next_pos < curr_pos)
        {
            count += (next_pos - curr_pos + 6) % 6;
        } else if (next_pos == curr_pos)
        {
            count += 6;
        } else
        {
            count += next_pos - curr_pos;
        }
        curr_pos = next_pos;
    }

    return count;
}

int part_2(string& str)
{
    unordered_map<char, int> colours {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    // use sorting method to sort randomised input string into r...r first, then from big (v...v) to small (o...o)
    sort(str.begin(), str.end(), [&](char x, char y) {
        // r must be the first characters
        if (x == 'r' || y == 'r')
            return (x == 'r' && y != 'r');
        
        // compare other characters from largest to smallest as normal
        return colours[x] > colours[y];
    });

    int count = 0;
    int curr_pos = 0;
    int next_pos = 0;

    for (auto& c : str) 
    {
        next_pos = colours[c];
        if (next_pos < curr_pos)
        {
            count += (next_pos - curr_pos + 6) % 6;
        } else if (next_pos == curr_pos)
        {
            count += 6;
        } else
        {
            count += next_pos - curr_pos;
        }
        curr_pos = next_pos;
    }

    return count;
}

int main()
{
    ifstream file("input.txt");
    string str;
    file >> str;
    // cin >> str;
    // part 1
    // cout << part_1(str) << endl;
    cout << part_2(str) << endl;
}