#include <bits/stdc++.h>

using namespace std;

int find_common(int first, int second, int exclude, vector<vector<int>> const& graph)
{
    for (auto value : graph[first])
    {
        if (value == exclude)
            continue;
        
        if (ranges::find(graph[second], value) != end(graph[second]))
            return value;
    }

    return -1;
}

int find_next(int first, std::set<int> const& exclude, vector<vector<int>> const& graph)
{
    for (auto value : graph[first])
    {
        if (not exclude.contains(value))
            return value;
    }

    return -1;
}

pair<int, int> find_coord(int value, vector<vector<int>> const& grid)
{
    for (int i{}; i < grid.size(); ++i)
    {
        auto it = ranges::find(grid[i], value);
        if (it != end(grid[i]))
            return {i, distance(begin(grid[i]), it)};
    }
    return {-1, -1};
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    vector<vector<int>> graph(2027, vector<int>{});
    
    string line;
    while(getline(cin, line))
    {
        int from, to;
        char trash;
        istringstream in{line};
        
        in >> from;
        
        while(in >> trash >> to)
        {
            graph[from].push_back(to);
            graph[to].push_back(from);
        }
    }
    
    vector<vector<int>> grid(41, vector<int>(41));

    auto it = find_if(begin(graph), end(graph), [](vector<int> const& v){return v.size() == 2;});
    int corner = distance(begin(graph), it);

    int first_child{it->front()};
    int second_child{it->back()};

    int x{};
    int y{};

    grid[x][y] = corner;
    grid[x][y + 1] = first_child;
    grid[x + 1][y] = second_child;

    int common = find_common(first_child, second_child, corner, graph);
    grid[x + 1][y + 1] = common;

    for(++x; x < grid.size() - 1; ++x)
    {
        int next = find_next(grid[x][y], {grid[x - 1][y], grid[x][y + 1]}, graph);
        if (next < 0)
            break;
        grid[x + 1][y] = next;
        
        if (common < 0)
            break;
        common = find_common(grid[x + 1][y], grid[x][y + 1], grid[x][y], graph);
        grid[x + 1][y + 1] = common;    

    }
    
    while(++y < grid[0].size() - 1)
    {   
        x = 0;
        int next = find_next(grid[x][y], {grid[x][y - 1], grid[x + 1][y]}, graph);
        if (next < 0)
            break;
        grid[x][y + 1] = next;

        for (++x; x < grid.size(); ++x)
        {
            common = find_common(grid[x - 1][y + 1], grid[x][y], grid[x - 1][y], graph);

            if (common < 0)
                break;

            grid[x][y + 1] = common;    
        }
    }

    auto a = find_coord(1, grid);
    auto b = find_coord(2, grid);
    auto c = find_coord(3, grid);
    auto d = find_coord(2026, grid);

    pair<int, int> real_a = {47, 30};
    pair<int, int> real_b = {29, 59};
    pair<int, int> real_c = {56, 35};

    using P = pair<int, int>;

    vector<function<P(P)>> transforms = {
        [](P p) { return P{ p.first,  p.second}; },
        [](P p) { return P{ p.second, -p.first}; },
        [](P p) { return P{-p.first, -p.second}; },
        [](P p) { return P{-p.second,  p.first}; },
        [](P p) { return P{ p.first, -p.second}; },
        [](P p) { return P{-p.second, -p.first}; },
        [](P p) { return P{-p.first,  p.second}; },
        [](P p) { return P{ p.second,  p.first}; }
    };

    for (auto& t : transforms) {
        P a_t = t(a);
        P b_t = t(b);
        P c_t = t(c);
        P d_t = t(d);

        if (b_t.first - a_t.first == real_b.first - real_a.first and b_t.second - a_t.second == real_b.second - real_a.second and
            c_t.first - a_t.first == real_c.first - real_a.first and c_t.second - a_t.second == real_c.second - real_a.second) {

            println("{},{}", real_a.first + d_t.first - a_t.first, real_a.second + d_t.second - a_t.second);
            break;
        }
    }

    return 0;
}