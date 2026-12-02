#include <bits/stdc++.h>

using namespace std;

int main()
{
    map<char, int> counts{};
    
    char instruction;
    while(cin >> instruction)
    {
        counts[instruction]++;
    }
    
    string order {"vbgyo"};
    auto it{find_if(rbegin(order), rend(order), [&counts](char c){return counts[c];})};
    order.erase(it.base(), end(order));

    int total{counts['r'] * 6};
    for (auto color : order)
        total += counts[color] * 6 - 1;

    println("{}", total);

    return  0;
}