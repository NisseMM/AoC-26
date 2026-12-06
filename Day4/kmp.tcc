#include <vector>

template<typename T>
std::vector<size_t> prefix_function(T const& s)
{
    size_t n{s.size()};
    std::vector<size_t> prefix_len(n, 0);

    for (size_t i{1}; i < n; ++i)
    {
        size_t j{prefix_len[i - 1]};

        while(j > 0 and s[j] != s[i])
            j = prefix_len[j - 1];

        if (s[j] == s[i])
            ++j;

        prefix_len[i] = j;
    }

    return prefix_len;
}