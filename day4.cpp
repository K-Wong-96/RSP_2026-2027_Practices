#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

int day4_task(string& barcode)
{
    int n = barcode.length();
    
    unordered_map<char, vector<int>> char_loc{};

    // storing already know char location
    for (int i = 0; i < n; i++)
    {
        if (barcode[i] != '?')
        {
            char_loc[barcode[i]].push_back(i);
        }
    }

    if (char_loc.size() == 0)
    {
        return 1;
    }

    // try different instruction length
    for (int k = 1; k <= n; k++)
    {
        // create vector to remember char 
        vector<char> pattern(k, '?');


        bool valid = true;

        for (auto c : char_loc) 
        {
            char character = c.first;

            for (int i : c.second)
            {
                int pos = i % k;

                if (pattern[pos] == '?')
                {
                    pattern[pos] = character;
                } else if (pattern[pos] != character)
                {
                    valid = false;
                    break;
                }
            }
            
            if (!valid)
            break;

        }

        
       if (valid)
       {
        return k;
       }
    }

    return n;    
}

int main() {
    // string barcode;
    // cin >> barcode;
    // cout << day4_task1(barcode) << endl;

    // for task 1
    ifstream file("input_day4.txt");
    vector<string> barcodes;
    string line;
    while (getline(file, line))
    {
        barcodes.push_back(line);
    }

    int sum = 0;

    string combined;    // for part2
    for (auto barcode : barcodes)
    {
        sum += day4_task(barcode);
        combined += barcode;
    }
    cout << sum << endl;                    // part 1
    cout << day4_task(combined) << endl;    // part 2
  
}