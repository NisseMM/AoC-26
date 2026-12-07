#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using pll = pair<ll, ll>;

map<string, string> instructions{};

pll operator+(pll const &p1, pll const &p2)
{
    return {p1.first + p2.first, p1.second + p2.second};
}

pll operator/(pll const &p1, ll scalar)
{
    return {p1.first / scalar, p1.second / scalar};
}

istream &operator>>(istream &in, pll &p)
{
    char trash{};
    return in >> p.first >> trash >> p.second;
}

const double EPS = 1e-9;
const int INF = 2;

// From cp-algorithms: https://cp-algorithms.com/linear_algebra/linear-system-gauss.html
int gauss(vector<vector<double>> a, vector<double> &ans)
{
    int n = (int)a.size();
    int m = (int)a[0].size() - 1;

    vector<int> where(m, -1);
    for (int col = 0, row = 0; col < m && row < n; ++col)
    {
        int sel = row;
        for (int i = row; i < n; ++i)
            if (abs(a[i][col]) > abs(a[sel][col]))
                sel = i;
        if (abs(a[sel][col]) < EPS)
            continue;
        for (int i = col; i <= m; ++i)
            swap(a[sel][i], a[row][i]);
        where[col] = row;

        for (int i = 0; i < n; ++i)
            if (i != row)
            {
                double c = a[i][col] / a[row][col];
                for (int j = col; j <= m; ++j)
                    a[i][j] -= a[row][j] * c;
            }
        ++row;
    }

    ans.assign(m, 0);
    for (int i = 0; i < m; ++i)
        if (where[i] != -1)
            ans[i] = a[where[i]][m] / a[where[i]][i];
    for (int i = 0; i < n; ++i)
    {
        double sum = 0;
        for (int j = 0; j < m; ++j)
            sum += ans[j] * a[i][j];
        if (abs(sum - a[i][m]) > EPS)
            return 0;
    }

    for (int i = 0; i < m; ++i)
        if (where[i] == -1)
            return INF;
    return 1;
}

enum class TYPE
{
    BETWEEN,
    FROM,
    AT
};

int main()
{
    string id;
    vector<tuple<TYPE, string, string, string>> instructions;

    map<string, int> mapping{};

    vector<double> B_x;
    vector<double> B_y;

    while (cin >> id)
    {
        string trash;
        cin >> trash;
        cin.get();

        char first_letter = cin.peek();

        if (first_letter == 'b')
        {
            string first, second;
            cin >> trash >> first >> trash >> second;

            B_x.push_back(0);
            B_y.push_back(0);

            instructions.push_back(
                {TYPE::BETWEEN, id, first, second});

            if (!mapping.contains(first))
                mapping[first] = mapping.size();

            if (!mapping.contains(second))
                mapping[second] = mapping.size();
        }
        else if (first_letter == 'a')
        {
            pll pos;
            cin >> trash >> pos;

            B_x.push_back(pos.first);
            B_y.push_back(pos.second);

            instructions.push_back(
                {TYPE::AT, id, "", ""});
        }
        else
        {
            pll offset;
            string second;

            cin >> offset >> trash >> second;

            B_x.push_back(offset.first);
            B_y.push_back(offset.second);

            instructions.push_back(
                {TYPE::FROM, id, "", second});

            if (!mapping.contains(second))
                mapping[second] = mapping.size();
        }

        if (!mapping.contains(id))
            mapping[id] = mapping.size();
    }

    int rows{static_cast<int>(instructions.size())};
    int cols{static_cast<int>(mapping.size())};

    vector<vector<double>> A(rows, vector<double>(cols, 0));

    for (int i{0}; i < rows; ++i)
    {
        auto [type, id, first, second] = instructions[i];

        if (type == TYPE::AT)
        {
            A[i][mapping.at(id)] += 1;
        }
        else if (type == TYPE::FROM)
        {
            A[i][mapping.at(id)] += 1;
            A[i][mapping.at(second)] -= 1;
        }
        else // BETWEEN
        {
            A[i][mapping.at(id)] -= 2;
            A[i][mapping.at(first)] += 1;
            A[i][mapping.at(second)] += 1;
        }
    }

    string target{"X"};
    set<string> relevant{target};
    bool changed{true};
    while (changed)
    {
        changed = false;
        for (auto [type, id, first, second] : instructions)
        {
            if (relevant.contains(id) or relevant.contains(first) or relevant.contains(second))
            {
                changed |= relevant.insert(id).second;
                changed |= relevant.insert(first).second;
                changed |= relevant.insert(second).second;
            }
        }
    }

    vector<vector<double>> matrix_x;
    vector<vector<double>> matrix_y;

    for (int i{0}; i < instructions.size(); ++i)
    {
        auto [type, id, first, second] = instructions[i];

        if (relevant.contains(id))
        {
            vector<double> row_x = A[i];
            vector<double> row_y = A[i];

            row_x.push_back(B_x[i]);
            row_y.push_back(B_y[i]);

            matrix_x.push_back(row_x);
            matrix_y.push_back(row_y);
        }
    }

    vector<double> ans_x, ans_y;

    println("Starting Gauss");
    gauss(matrix_x, ans_x);
    gauss(matrix_y, ans_y);

    println("{},{}", ans_x[mapping[target]], ans_y[mapping[target]]);

    return 0;
}