// https://github.com/kssaaaaaaaaaaan/kyopro
// https://github.com/ei1333/library
// 自作の比較関数で並べるコンテナのテンプレート
// sort / set / map / priority_queue で比較関数の渡し方がそれぞれ違うのでまとめる
//
// 注意点
// - 比較関数は「a が b より前に来るなら true」を返す (strict weak ordering)
//   a == b のとき true を返す (<= を使う) と sort が壊れる
// - set / map は cmp(a, b) と cmp(b, a) が両方 false の要素を「同じ要素」とみなす
//   比較に使わないメンバだけが違う要素は重複扱いで insert されない
// - priority_queue は「cmp で一番後ろに来る要素」が top になる
//   つまり less で最大、greater で最小が top。sort とは向きが逆に見える
#include <bits/stdc++.h>
using namespace std;

struct P {
    int x, y;
};

// 方法 1: operator< を定義する
// sort, set, map, priority_queue のすべてで比較関数を渡さずに使える
struct Q {
    int x, y;
    bool operator<(const Q &o) const {
        if (x != o.x) return x < o.x;
        return y > o.y; // x 昇順, x が同じなら y 降順
    }
};

// 方法 2: 比較用の構造体 (関数オブジェクト) を作る
// 型として渡せるので set / map / priority_queue のテンプレート引数にそのまま書ける
struct CmpP {
    bool operator()(const P &a, const P &b) const {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    }
};

int main() {
    // ===== sort =====
    vector<P> v = {{3, 1}, {1, 2}, {1, 1}, {2, 5}};

    // ラムダを第 3 引数に渡す。一番手軽
    sort(v.begin(), v.end(), [](const P &a, const P &b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    // 関数オブジェクトでもよい
    sort(v.begin(), v.end(), CmpP());

    // 降順
    vector<int> a = {3, 1, 4, 1, 5};
    sort(a.begin(), a.end(), greater<int>());
    sort(a.rbegin(), a.rend()); // これも降順

    // キーで比較するなら tie を使うと短く書ける
    sort(v.begin(), v.end(), [](const P &a, const P &b) {
        return tie(a.x, a.y) < tie(b.x, b.y);
    });

    // 同じ値の要素の元の順序を保ちたいときは stable_sort
    stable_sort(v.begin(), v.end(), [](const P &a, const P &b) { return a.x < b.x; });

    // 添字を値の順に並べる (argsort)
    vector<int> idx(a.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int i, int j) { return a[i] < a[j]; });

    // ===== set / map =====
    // 降順
    set<int, greater<int>> s1;
    map<int, int, greater<int>> m1;

    // 関数オブジェクトを型として渡す
    set<P, CmpP> s2;
    map<P, int, CmpP> m2;
    s2.insert({1, 2});

    // operator< を定義した型はそのまま使える
    set<Q> s3;
    map<Q, int> m3;

    // ラムダを使う: 型は decltype で書き、オブジェクトをコンストラクタに渡す
    auto cmp = [](const P &a, const P &b) { return a.x < b.x; };
    set<P, decltype(cmp)> s4(cmp);
    map<P, int, decltype(cmp)> m4(cmp);
    // C++20 以降は キャプチャなしラムダなら s4(cmp) の (cmp) を省略できる

    // キャプチャありラムダ (外部の配列を参照して比較するなど)
    vector<int> val = {5, 3, 8};
    auto cmp2 = [&](int i, int j) {
        if (val[i] != val[j]) return val[i] < val[j];
        return i < j; // 値が同じ添字を同一視させないためのタイブレーク
    };
    set<int, decltype(cmp2)> s5(cmp2);
    // 注意: 要素が set に入っている間に val を書き換えると順序が壊れる
    //       書き換えるなら erase → 更新 → insert の順で行う

    // ===== priority_queue =====
    // デフォルトは最大値が top
    priority_queue<int> pq1;
    // 最小値が top。第 2 引数の vector<int> も省略できない
    priority_queue<int, vector<int>, greater<int>> pq2;

    // pair は first, second の辞書順で比較される
    // ダイクストラ法: (距離, 頂点) を最小から取り出す
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq3;

    // 関数オブジェクトを型として渡す
    // CmpP は x 昇順なので、x が最大の要素が top になる
    priority_queue<P, vector<P>, CmpP> pq4;

    // operator< を定義した型はそのまま使える
    priority_queue<Q> pq5;

    // ラムダを使う: set と同じく decltype とコンストラクタ引数
    // x が最小の要素を top にしたいなら > で比較する
    auto cmp3 = [](const P &a, const P &b) { return a.x > b.x; };
    priority_queue<P, vector<P>, decltype(cmp3)> pq6(cmp3);
    pq6.push({3, 0});
    pq6.push({1, 0});
    pq6.push({2, 0});
    cout << pq6.top().x << "\n"; // 1

    return 0;
}
