#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using pll = pair<ll, ll>;

map<string, string> instructions{};

pll operator+(pll const& p1, pll const& p2)
{
    return {p1.first + p2.first, p1.second + p2.second};
}

pll operator/(pll const& p1, ll scalar)
{
    return {p1.first / scalar, p1.second / scalar};
}

istream& operator>>(istream& in, pll & p)
{
    char trash{};
    return in >> p.first >> trash >> p.second;
}

struct Node
{
    virtual pll val() = 0;
};

struct Between : public Node
{
    Between(    Node* n1, Node* n2)
        : n1{n1}, n2{n2}
    {}

    Node* n1;
    Node* n2;
    
    pll val()
    {
        return (n1->val() + n2->val())/2ll;
    }
};

struct From : public Node
{
    From(Node* n, pll const& d)
        : coord{n}, dist{d}
    {}

    Node* coord;
    pll dist;
    
    pll val()
    {
        return coord->val() + dist; 
    }
};

struct At : public Node
{
    At(pll const& p)
        : coord{p}
    {}

    pll coord;

    pll val()
    {
        return coord; 
    }
};

Node* make_node(string const& input)
{
    istringstream in{input};
    string trash;
    in >> trash;
    in.get();
    char first_letter{in.peek()};
    println("{}", input);
    println("{}", first_letter);
    
    if (first_letter == 'b')
    {
        string first, second;
        in >> trash >> first >> trash >> second;
        
        println("{} <-> {}", first, second);
        Node* n1{make_node(instructions[first])};
        Node* n2{make_node(instructions[second])};

        return new Between(n1, n2);
    }
    else if (first_letter == 'a')
    {
        pll first;
        in >> trash >> first;
        println("{}", first);
        return new At(first);
    }
    else
    {
        string second;
        pll first;
        in >> first >> trash >> second;
        
        println("{} -> {}", first, second);
        Node* n{make_node(instructions[second])};

        return new From(n, first);
    }
}
    
int main()
{
    string id{};
    while(cin >> id)
    {
        string inst{};
        getline(cin, inst);

        instructions[id] = inst;
    }

    println("{}", instructions);

    string shovel_inst = instructions.find("B")->second;
    println("{}", shovel_inst);

    Node* top{make_node(shovel_inst)};
    println("SHOVEL AT {}", top->val());

    return 0;
}