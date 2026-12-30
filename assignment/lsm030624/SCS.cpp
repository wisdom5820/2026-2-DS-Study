/*
1. 사용한 AI (model 까지) :
    Chat GPT 6 Astra

2. 과제에서 활용한 부분 :
    알고리즘 설계 및 함수 구현에 있어서 활용하였습니다.

3. 어떤 도움이 필요했는지 :
    모든 정사각형의 테두리 문자열을 직접 추출하고 회전시켜 비교하는 방식으로는 수행 시간 제한을 만족하기 어려워,
    불필요한 탐색을 줄이고 문자열을 효율적으로 비교하는 자료구조 및 알고리즘 설계에 도움이 필요하였습니다.

4. AI 제시 코드에서 추가, 개선한 부분 :
    직접 추가하거나 수정한 부분은 없습니다.
    AI를 활용하여 코드의 토큰 수를 줄이고, 중복 연산을 최소화하여 수행 시간을 단축하였습니다.
*/

#include <bits/stdc++.h>
using namespace std;
using Key = uint64_t;

// 접미 자동자. 1은 루트, 0은 루트에서 일치가 끊겼을 때 쓰는 보조 상태.
array<int, 2> go[16000] = {{1, 1}};
int suffix[16000], max_len[16000] = {-1};

int nodes = 1, last = 1, k, n, d, answer;
string pattern, image;
unordered_set<Key> rotations;
vector<Key> border;

void input() {
    ios::sync_with_stdio(false);
    cin >> k >> pattern >> n;
    d = k - 1;
    string row;
    for (int i = 0; i < n; ++i) {
        cin >> row;
        image += row;
    }
} // end of input()

void extend(int bit) {
    int p = last, u = ++nodes;
    last = u;
    max_len[u] = max_len[p] + 1;
    while (!go[p][bit]) {
        go[p][bit] = u;
        p = suffix[p];
    }
    int q = go[p][bit];
    suffix[u] = q;
    int len = max_len[p] + 1;
    if (max_len[q] == len) return;

    int clone = ++nodes;
    go[clone] = go[q];
    suffix[clone] = suffix[q];
    max_len[clone] = len;
    while (go[p][bit] == q) {
        go[p][bit] = clone;
        p = suffix[p];
    }
    suffix[u] = suffix[q] = clone;
} // end of extend()

struct Matcher {
    int v = 1, len = 0;
    // 마지막 d글자가 패턴에 있으면 그 구간의 고유 번호, 없으면 0.
    int read(char c) {
        int b = c - '0';
        while (!go[v][b]) {
            v = suffix[v];
            len = max_len[v];
        }
        v = go[v][b];
        return ++len >= d ? v : 0;
    }
}; // end of Matcher

// pos는 읽기 시작할 칸, base는 첫 정사각형의 왼쪽 위 칸.
void scan(int pos, int stride, int base, int shift) {
    Matcher match;
    for (int i = 1; i < n; ++i, pos += stride) {
        int id = match.read(image[pos]);
        if (id) border[base + (i - d) * stride] |= Key(id) << shift;
    }
} // end of span()

void build_rotations() {
    int m = 4 * d, id[4000];
    pattern += pattern;
    for (char c : pattern) extend(c - '0');
    // d글자 뒤에 한 글자를 붙이면 마지막 d글자만 남긴다.
    for (auto& edges : go)
        for (int& v : edges)
            if (max_len[suffix[v]] >= d) v = suffix[v];

    Matcher match;
    for (int i = 0; i < 2 * m; ++i)
        id[i % m] = match.read(pattern[i]);

    // 각 회전을 16비트 번호 네 개로 표현한다.
    for (int i = 0; i < m; ++i) {
        Key key = 0;
        for (int j = 0; j < m; j += d)
            key = (key << 16) | id[(i + j) % m];
        rotations.insert(key);
    }
} // end of build_rotations()

void count_matches() {
    border.resize(n * n);
    int end = n - 1, w = n - k;
    for (int i = 0; i <= w; ++i) {
        scan(i * n,              1, i * n,     48); // 위
        scan(i + d,              n, i,         32); // 오른쪽
        scan((i + d) * n + end, -1, i * n + w, 16); // 아래
        scan(end * n + i,       -n, w * n + i,  0); // 왼쪽
    }
    for (Key x : border)
        if (x >> 48) answer += rotations.count(x);
} // end of count_matches()

void output() {
    cout << answer << '\n';
} // end of output()

int main() {
    input();
    build_rotations();
    count_matches();
    output();
} // end of main()
