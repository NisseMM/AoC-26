#include <bits/stdc++.h>

using namespace std;

int main()
{
    string s;
    size_t total{};
    string ls{};
    while (getline(cin, ls))
    {
        s += ls;
    }

    for (unsigned long long group_len{1}; group_len <= s.size(); ++group_len)
    {
        unsigned long long num_groups{ceil(s.size() * 1.0 / group_len)};
        unsigned long long answer{group_len};
        for (unsigned long long i{}; i < group_len; ++i)
        {
            char curr{s[i]};
            bool equal{true};
            for (unsigned long long group{1}; group < num_groups; ++group)
            {
                if (group * group_len + i >= s.size())
                    continue;

                char next{s[group * group_len + i]};

                if (curr == '?')
                {
                    curr = next;
                    continue;
                }

                if (next == '?')
                    continue;

                if (curr != next)
                {
                    equal = false;
                    break;
                }

                curr = next;
            }

            if (not equal)
            {
                answer = 0;
                break;
            }
        }

        if (answer)
        {
            total += answer;
            break;
        }
    }

    println("{}", total);

    return 0;
}