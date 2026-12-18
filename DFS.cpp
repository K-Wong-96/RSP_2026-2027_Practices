#include <iostream>
#include <vector>

using namespace std;

void dfs_helper(vector<vector<int>> &connection, vector<bool> &visited, int v, vector<int> &result)
{
    visited[v] = true;
    result.push_back(v);

    for (int c : connection[v])
    {
        if (visited[c] == false)
        {
            dfs_helper(connection, visited, c, result);
        }
    }
}

vector<int> dfs(vector<vector<int>> &connection)
{
    vector<bool> visited(connection.size(), false);
    vector<int> result;

    for (int i = 0; i < connection.size(); i++)
    {
        if (visited[i] == false)
        {
            dfs_helper(connection, visited, i, result);
        }
    }

    return result;
}


int main()
{
    vector<vector<int>> connection = {
        {2}, {0, 2}, {0, 1, 3}, {2}, {5}, {4}
    };

    vector<int> result = dfs(connection);

    for (const auto &c : result)
    {
        cout << c << " ";
    }

    cout << endl;
}