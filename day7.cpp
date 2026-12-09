#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>
#include <vector>
#include <fstream>

using namespace std;

struct Coordinates {
    int x;
    int y;

};

enum InstructionType {
    at, between, from
};

struct Instruction
{
    Coordinates coordinates;
    string loc;
    InstructionType type;
    string sc1;
    string sc2;
};

pair<int, int> parse_coordinates(const string& s)
{
    size_t comma = s.find(',');
    
    int x = stoi(s.substr(0, comma));
    int y = stoi(s.substr(comma + 1));

    return {x, y};
}

Instruction parse_instruction(const string s)
{
    stringstream ss(s);
    string word;
    vector<string> words;

    while (ss >> word)
        words.push_back(word);
    
    Instruction inst;
    inst.loc = words[0];

    if (words[2] == "at")
    {
        inst.type = at;
        auto c = parse_coordinates(words[3]);
        inst.coordinates.x = c.first;
        inst.coordinates.y = c.second;
    } else if (words[3] == "from")
    {
        inst.type = from;
        auto c = parse_coordinates(words[2]);
        inst.coordinates.x = c.first;
        inst.coordinates.y = c.second;
        inst.sc1 = words[4];
    } else if (words[2] == "between")
    {
        inst.type = between;
        inst.sc1 = words[3];
        inst.sc2 = words[5];
    }

    return inst;
}

bool calculate(Instruction& inst, unordered_map<string, Coordinates>& locations)
{
    switch (inst.type)
    {
    case at:
        locations[inst.loc] = {inst.coordinates.x, inst.coordinates.y};
        return true;
        break;
    
    case from:
        {    
            auto it = locations.find(inst.sc1);
            if (it != locations.end())
            {
                locations[inst.loc] = {it->second.x + inst.coordinates.x, it->second.y + inst.coordinates.y};
                return true;
            }
            return false;
            break;
        }

    case between:
        {
            auto it1 = locations.find(inst.sc1);
            auto it2 = locations.find(inst.sc2);

            if (it1 == locations.end() || it2 == locations.end())
                return false;

            locations[inst.loc] = {(it1->second.x + it2->second.x) / 2, (it1->second.y + it2->second.y) / 2};

            return true;
            break;
        }
    }

    return false;
}


bool part1(string loc, unordered_map<string, Instruction>& instructions, unordered_map<string, Coordinates>& locations)
{
    if (locations.find(loc) != locations.end())
    {
        return true;
    } 
    auto it = instructions.find(loc);
    if (it == instructions.end()) return false;

    Instruction& inst = it->second;

    switch (inst.type)
    {
        case at:
            return calculate(inst, locations);
        
        case from:
            if (!part1(inst.sc1, instructions, locations)) return false;
            
            return calculate(inst, locations);
            
        case between:
            if (!part1(inst.sc1, instructions, locations)) return false;

            if (!part1(inst.sc2, instructions, locations)) return false;

            return calculate(inst, locations);
    }

    return false;
}

int main()
{
    ifstream file("input_day7.txt");
    string line;
    unordered_map<string, Instruction> instructions;
    unordered_map<string, Coordinates> locations;

    string target = "SHOVEL";
    string target2 = "WTRPVS";
    while (getline(file, line))
    {
        Instruction inst = parse_instruction(line);
        instructions[inst.loc] = inst;
    }

    if (part1(target, instructions, locations))
    {
        cout << locations[target].x << ", "
             << locations[target].y << '\n';
    } else
    {
        cout << "Could not resolve " << target << '\n';
    }

    if (part1(target2, instructions, locations))
    {
        cout << locations[target2].x << ", "
             << locations[target2].y << '\n';
    } else
    {
        cout << "Could not resolve " << target2 << '\n';
    }
}