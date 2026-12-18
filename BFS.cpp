#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// connected graph
vector<int> bfs(vector<vector<int>> &connection)
{
    vector<int> result;
    vector<bool> visited(connection.size(), false);
    int src = 0;

    queue<int> q;

    visited[src] = true;
    q.push(src);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        result.push_back(curr);

        for (const auto c : connection[curr])
        {
            if (visited[c] == false)
            {
                visited[c] = true;
                q.push(c);
            }
        }
    }

    return result;
}

int main()
{
    vector<vector<int>> connection = {
        {1, 3},
        {0, 4},
        {3, 4},
        {0, 2, 4},
        {1, 2, 4}
    };

    vector<int> result = bfs(connection);

    for (int i : result)
    {
        cout << i << " ";
    }
    cout << endl;
}