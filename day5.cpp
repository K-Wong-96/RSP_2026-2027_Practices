#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;


enum class ButtonType{
    Append,
    Mult,
    Div,
    Replace,
    Oct,
    bksp
};

struct Button{
    ButtonType type;
    int val1;
    int val2;
};

int decToOct (int num)
{
    if (num == 0)
    {
        return 0;
    }
    string s;

    while (num > 0)
    {
        s += (num % 8) + '0';
        num /= 8;
    }
    reverse(s.begin(), s.end());
    return stoi(s);
}

int operation (const Button& button, int num)
{
    switch(button.type)
    {
        case ButtonType::Append:
            return num * 10 + button.val1;
            break;
        case ButtonType::Mult:
            return num * button.val1;
            break;
        case ButtonType::Div:
            return num / button.val1;
            break;
        case ButtonType::Replace: {
            string num_str = to_string(num);
            char val1_char = static_cast<char>(button.val1 + '0');
            char val2_char = static_cast<char>(button.val2 + '0');
            for (auto& c : num_str)
            {
                if (c == val1_char)
                {
                    c = val2_char;
                }
            }
            return stoi(num_str);
            break;
        }
        case ButtonType::Oct:
            return decToOct(num);
            break;
        case ButtonType::bksp:
            return num / 10;

    }
    return num;
}

int part_1 (const vector<Button>& operations)
{
    unordered_set<int> total_nums{0};
    unordered_set<int> nums{0};
    for (int press = 0; press < 3; press++)
    {
        unordered_set<int> new_nums;
        
        for (int num : nums)
        {
            for (const Button& b : operations)
            {
                int new_num = operation(b, num);
                new_nums.insert(new_num);
            }
        }
        nums = new_nums; 
        total_nums.insert(nums.begin(), nums.end());
    }

    long long sum = 0;
    for (int num : total_nums)
    {
        sum += num;
    }

    return sum;
}

int part_2 (const vector<Button>& operations)
{
    unordered_set<int> visited{0};
    queue<int> pending;

    pending.push(0);
    while (!pending.empty())
    {
        int curr = pending.front();
        pending.pop();

        for (const Button& b : operations)
        {
            int new_num = operation(b, curr);
            if (new_num < 10000 && visited.insert(new_num).second)
            {
                pending.push(new_num);
            } 
        }
    }

    long long sum = 0;
    for (int num : visited)
    {
        sum += num;
    }

    return sum;

}

int main()
{
    vector<Button> operations = {
        {ButtonType::Mult, 9, -1},
        {ButtonType::Replace, 0, 3},
        {ButtonType::Div, 3, -1},
        {ButtonType::Mult, 5, -1},
        {ButtonType::Append, 5, -1},
        {ButtonType::Oct, -1, -1},
        {ButtonType::Replace, 1, 9},
        {ButtonType::Append, 9, -1},
        {ButtonType::bksp, -1, -1},
    };
    
    cout << part_1(operations) << endl;
    cout << part_2(operations) << endl;
}