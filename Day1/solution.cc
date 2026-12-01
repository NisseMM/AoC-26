#include <map>
#include <vector>
#include <iostream>
#include <algorithm>
#include <iterator>
#include <print>
#include <numeric>

int main()
{
    std::map<int, int> id_counts{};

    auto insert_count = [&id_counts] (int c){id_counts[c]++;};
    std::for_each(std::istream_iterator<int>(std::cin), std::istream_iterator<int>(), insert_count);

    using pii = std::pair<int, int>;
    std::vector<pii> counts(begin(id_counts), end(id_counts));

    auto sort_by_greater_count = [](pii const& p1, pii const& p2){return p1.second > p2.second;};

    std::sort(begin(counts), end(counts), sort_by_greater_count);
    
    auto multiply_id = [](unsigned long long value, pii const& p){return  value * p.first;};
    auto max_prod = std::accumulate(begin(counts), std::next(begin(counts), 3), 1ull, multiply_id);
    auto min_prod = std::accumulate(std::prev(end(counts), 3), end(counts), 1ull, multiply_id);
 
    std::print("\nmax: {}\n\nmin: {}\n\n", max_prod, min_prod);
    return 0;
}