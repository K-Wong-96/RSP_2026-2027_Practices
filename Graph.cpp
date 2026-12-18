#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<int> shortest_dist(vector<vector<vector<int>>> &adj, int src)
{
    int n = adj.size();

    // min heap storing {distance, vertex}
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

    vector<int> distance(n, INT16_MAX);

    distance[src] = 0;
    pq.push({0, src});

    while (!pq.empty())
    {
        int d = pq.top()[0];
        int u = pq.top()[1];
        pq.pop();

        if (d > distance[u])
        {
            continue;
        }

        for (const auto &neighbour : adj[u])
        {
            int v = neighbour[0];
            int weight = neighbour[1];

            if (distance[v] > d + weight)
            {
                distance[v] = d + weight;
                pq.push({distance[v], v});
            }
        }
    }

    return distance;
}

int main()
{
    vector<vector<vector<int>>> adj = {
        {{1, 3}, {3, 6}, {4, 2}},
        {{2, 2}, {3, 1}},
        {{0, 10}, {1, 2}, {4, 1}},
        {{0, 6}, {2, 8}, {4, 5}},
        {{0, 2}, {3, 5}, {2, 1}}
    };

    int src = 0;

    vector<int> result = shortest_dist(adj, src);

    for (const auto d : result)
    {
        cout << d << " ";
    }
    cout << endl;
}