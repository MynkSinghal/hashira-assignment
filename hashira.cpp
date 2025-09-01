#include <bits/stdc++.h>
using namespace std;

long long from_base(const string &s, int base) {
    long long v = 0;
    for (char c : s) {
        int d;
        if ('0' <= c && c <= '9') d = c - '0';
        else if ('a' <= c && c <= 'z') d = 10 + (c - 'a');
        else if ('A' <= c && c <= 'Z') d = 10 + (c - 'A');
        else continue;
        if (d >= base) throw runtime_error("digit out of range");
        v = v * base + d;
        if (v < 0) throw runtime_error("overflow detected");
    }
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string json, line;
    while (getline(cin, line)) json += line + "\n";

    
    regex re(R"xx("(\d+)"\s*:\s*\{\s*"base"\s*:\s*"(\d+)"\s*,\s*"value"\s*:\s*"([0-9A-Za-z]+)")xx");
    vector<tuple<long long,int,string>> entries;
    for (auto it = sregex_iterator(json.begin(), json.end(), re); it != sregex_iterator(); ++it) {
        long long x = stoll((*it)[1]);
        int base = stoi((*it)[2]);
        string val = (*it)[3];
        entries.push_back({x, base, val});
    }

    if (entries.size() < 2) { cout << 0 << "\n"; return 0; }

    sort(entries.begin(), entries.end(), [](auto &a, auto &b){ return get<0>(a) < get<0>(b); });
    auto [x1, b1, s1] = entries[0];
    auto [x2, b2, s2] = entries[1];

    long long y1 = from_base(s1, b1);
    long long y2 = from_base(s2, b2);

    
    long long constant = (y1 * 2) - y2;

    cout << constant << "\n";
    return 0;
}
