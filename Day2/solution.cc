#include <bits/stdc++.h>

std::map<char, int> mapping{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

int dist(char c)
{
    static char current_waypoint{'r'};
    
    int d{mapping[c] - mapping[current_waypoint]};
    current_waypoint = c;
    return d <= 0 ? d + 6 : d;
}

int main()
{
    char next_waypoint;
    long long total_dist{};

    while (std::cin >> next_waypoint)
        total_dist += dist(next_waypoint);

    std::println("Total dist: {}", total_dist);

    return 0;
}