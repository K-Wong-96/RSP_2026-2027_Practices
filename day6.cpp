#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <queue>
#include <fstream>

using namespace std;

unordered_map<int, int> BFS (int start, unordered_map<int, vector<int>>& graph)
{
    unordered_map<int, int> distance;
    queue<int> q;

    distance[start] = 0;
    q.push(start);

    while(!q.empty())
    {
        int curr = q.front();
        q.pop();

        for (int neighbour : graph[curr])
        {
            // not visited
            if (distance.find(neighbour) == distance.end())
            {
                distance[neighbour] = distance[curr] + 1;
                q.push(neighbour);
            }
        }
    }
    return distance;
}

int part1 (vector<string>& input)
{
    unordered_map<int, vector<int>> graph;
    vector<int> corners;

    for (const string& s : input)
    {
        size_t pos = s.find('-');
        int ID = stoi(s.substr(0, pos));
        string connections = s.substr(pos + 1);

        stringstream ss(connections);
        string connected;
        while (getline(ss, connected, ','))
        {
            int neighbour = stoi(connected);
            // non-directional
            graph[ID].push_back(neighbour);
            graph[neighbour].push_back(ID);
        }
    }

    for (const auto& [ID, neighbours] : graph)
    {
        if (neighbours.size() == 2) 
            corners.push_back(ID);
    }

    unordered_map<int, vector<int>> all_distances;
    for (auto& c : corners)
    {
        auto distance = BFS(c, graph);

        for (const auto& [ID, dist] : distance)
        {
            all_distances[ID].push_back(dist);
        }
    }
    
    for (auto& [ID, distances] : all_distances)
    {
        if (distances[0] == distances[1] && distances[1] == distances[2] && distances[2] == distances[3])
        {
            return ID;
        }
    }

    return -1;
}

pair<int, int> part2_coordinates (vector<string>& input)
{
    unordered_map<int, vector<int>> graph;
    vector<int> corners;

    for (const string& s : input)
    {
        size_t pos = s.find('-');
        int ID = stoi(s.substr(0, pos));
        string connections = s.substr(pos + 1);

        stringstream ss(connections);
        string connected;
        while (getline(ss, connected, ','))
        {
            int neighbour = stoi(connected);
            // non-directional
            graph[ID].push_back(neighbour);
            graph[neighbour].push_back(ID);
        }
    }

    for (const auto& [ID, neighbours] : graph)
    {
        if (neighbours.size() == 2) 
            corners.push_back(ID);
    }

    // choose one arbitrary origin from 1 of the 4 corners
    int origin = corners[0];
    auto dA = BFS(origin, graph);

    // find opposite corner D = (Dx, Dy)
    int opp_ID = -1;
    int max_dist = -1;
    for (int c : corners)
    {
        if (c != origin && dA[c] > max_dist)
        {
            max_dist = dA[c];
            opp_ID = c;
        }
    }

    // find adjacent
    vector<int> adjacents;
    for (int c : corners)
    {
        if (c != origin && c != opp_ID)
        {
            adjacents.push_back(c);
        }
    }


    // find the 2 adjacent corners B = (Dx, 0), C = (0, Dy)
    int right_ID = -1;
    int up_ID = -1;
    for (int c : corners)
    {
        if (c != origin && c != opp_ID)
        {
            if (right_ID == -1)
            {
                right_ID = c;
            } else
            {
                up_ID = c;
            }
        }
    }

    int Dx = dA[right_ID];
    int Dy = dA[up_ID];
    auto dB = BFS(right_ID, graph);
    auto dC = BFS(up_ID, graph);

    // find relative coordinate
    unordered_map<int, pair<long long, long long>> relative;
    for (const auto& [ID, neighbours] : graph)
    {
        long long x = (dA[ID] + dC[ID] - Dy) / 2;
        long long y = (dA[ID] + dB[ID] - Dx) / 2;

        relative[ID] = {x, y};
    }

}

int main()
{
    ifstream file("input_day6.txt");
    vector<string> inputs;
    string line;
    while (getline(file, line))
    {
        inputs.push_back(line);
    }

    cout << part1(inputs) << endl;
}