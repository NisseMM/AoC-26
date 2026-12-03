#include <bits/stdc++.h>

using namespace std;

int main()
{
    vector<vector<bool>> grid{};
    size_t total{};

    auto is_tree = [](char c){ return c == '#'; };

    string line;
    while (getline(cin, line))
    {
        istringstream in{line};
        grid.emplace_back();
        transform(istream_iterator<char>(in), istream_iterator<char>(), 
                  back_insert_iterator(grid.back()), is_tree);
    }

    const size_t rows{grid.size()};    
    const size_t cols{grid.back().size()};    

    for (size_t row{}; row < rows - 1; ++row)
    {
        for (size_t col{}; col < cols - 1; ++col)
        {
            if (not grid[row][col])
                continue;

            size_t max_y_dist{rows - row};
            size_t max_x_dist{cols - col};

            size_t max_dist{min(max_x_dist, max_y_dist)};
            for (size_t dist{1}; dist < max_dist; ++dist)
            {
                if (grid[row + dist][col] and grid[row][col + dist] and grid[row + dist][col + dist])
                    ++total;
            }
        }
    }

    println("{}", total);

    return 0;
}