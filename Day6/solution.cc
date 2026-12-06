#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using d = double;
using pll = pair<ll, ll>;

using dtype = ll;

/*
    Author Nils Jakobsson - Nilja985

*/

#define INF 100000000

vector<vector<int>> G;
vector<bool> visited;
queue<int> next_up;
vector<int> parents, dists;

void bfs(int start)
{
    next_up.push(start);
    visited[start] = true;
    while(not next_up.empty())
    {
        int current = next_up.front(); next_up.pop();
        for (auto child : G[current])
        {
            if (not visited[child])
            {
                next_up.push(child);
                dists[child] = dists[current] + 1;
                parents[child] = current;
                visited[child] = true;
            }
        }
    }
}

vector<int> path{}; //has path
void get_path(int end)
{
    if (not visited[end])
    {
        //no path
        return;
    }
    else
    {
        for (int current{end}; current != -1; current = parents[current])
        {
            path.push_back(current);
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int num_nodes{2027};
    G.assign(num_nodes, vector<int>{});

    string line;
    while(getline(cin, line))
    {
        int from, to;
        char trash;
        istringstream in{line};

        in >> from;
        
        while(in >> trash >> to)
        {
            G[from].push_back(to);
            G[to].push_back(from);
        }
    }
    
    vector<int> max_dists{};
    for (int i{}; i < G.size(); ++i)
    {
        if (G[i].empty())
        {
            max_dists.emplace_back(INF);
            continue;
        }

        parents.assign(num_nodes, -1);
        dists.assign(num_nodes, 0);
        visited.assign(num_nodes, false);
        
        bfs(i);
        
        auto max = max_element(begin(dists), end(dists));
        max_dists.push_back(*max);
    }

    auto min_node = min_element(begin(max_dists), end(max_dists));
    println("{}", distance(begin(max_dists), min_node));

    return 0;
}