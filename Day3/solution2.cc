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
            
            size_t max_dist{min(rows, max_y_dist)};
            for (size_t dist{1}; dist < max_dist; ++dist)
            {
                for (size_t d1{1}; d1 < max_x_dist; ++d1)
                {                                           
                    size_t d2{dist - d1};
                    if (d2 > col)
                        continue;
                    
                    if (grid[row + d2][col + d1] and grid[row + d1][col - d2] and grid[row + dist][col + d1 - d2])
                        ++total;
                }
            }
        }
    }

    println("{}", total);

    return 0;
}