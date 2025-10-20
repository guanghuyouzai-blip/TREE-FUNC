#include <algorithm>  // std::swap, std::minmax を使うために追加
#include <numeric>
#include <vector>

/**
 * @brief Disjoint Set Union (Union-Find Tree)
 * * AtCoder Library (ACL) の dsu クラスのメソッド名に合わせています。
 */
class DSU {
   private:
    // parent[i]: iの親のインデックス (ルートの場合、-サイズ)
    std::vector<int> parent;
    int _n;

   public:
    /**
     * @brief DSUを初期化します。
     * @param n 要素数
     */
    DSU(int n) : _n(n) {
        // 全ての要素を初期状態 (自身がルート、サイズ1) に設定
        parent.assign(n, -1);
    }

    /**
     * @brief 要素xが属する集合のルートのインデックスを返します。
     * (経路圧縮を行います)
     * @param x 探索する要素のインデックス
     * @return ルートのインデックス (集合の代表元)
     */
    int leader(int x) {  // 修正: find -> leader
        if (parent[x] < 0) {
            return x;  // ルート要素
        }
        // 経路圧縮
        return parent[x] = leader(parent[x]);
    }

    /**
     * @brief 2つの要素x, yが属する集合を結合（マージ）します。
     * (サイズによる統合を行います)
     * @param x 要素xのインデックス
     * @param y 要素yのインデックス
     * @return 結合が行われたかどうか (もともと同じ集合でなければtrue)
     */
    bool merge(int x, int y) {  // 修正: unite -> merge
        int root_x = leader(x);
        int root_y = leader(y);

        if (root_x == root_y) {
            return false;  // すでに同じ集合
        }

        // サイズの大きい方に小さい方を結合 (サイズによる統合)
        if (-parent[root_x] < -parent[root_y]) {
            std::swap(root_x, root_y);
        }

        // サイズの更新: parent[root_x]は負の値でサイズを表す
        parent[root_x] += parent[root_y];
        // root_yの親をroot_xに設定
        parent[root_y] = root_x;

        return true;
    }

    /**
     * @brief 2つの要素x, yが同じ集合に属するか判定します。
     * @param x 要素xのインデックス
     * @param y 要素yのインデックス
     * @return 同じ集合に属するならtrue
     */
    bool same(int x, int y) { return leader(x) == leader(y); }

    /**
     * @brief 要素xが属する集合のサイズを返します。
     * @param x 要素xのインデックス
     * @return 集合の要素数
     */
    int size(int x) {
        // ルート要素のparent値は負の値でサイズを表す
        return -parent[leader(x)];
    }

    /**
     * @brief 全ての集合のルート要素（代表元）のインデックスをリストで返します。
     * @return ルート要素のインデックスのリスト
     */
    std::vector<int> leaders() {
        std::vector<int> ls;
        for (int i = 0; i < _n; ++i) {
            if (parent[i] < 0) {
                ls.push_back(i);
            }
        }
        return ls;
    }

    /**
     * @brief 全ての集合をリストのリストとして返します。
     * (例: [[0, 2], [1, 3, 4]])
     * @return 集合のグループ分け
     */
    std::vector<std::vector<int>> groups() {
        // 各要素が属するルートに対応付ける
        std::vector<int> leader_buf(_n);
        for (int i = 0; i < _n; ++i) {
            leader_buf[i] = leader(i);
        }

        // ルートとそのグループを対応付けるマップを作成
        std::vector<std::vector<int>> result;
        std::vector<int> leader_to_id(_n, -1);
        int current_id = 0;

        for (int i = 0; i < _n; ++i) {
            int l = leader_buf[i];
            if (leader_to_id[l] == -1) {
                leader_to_id[l] = current_id++;
                result.emplace_back();
            }
            result[leader_to_id[l]].push_back(i);
        }
        return result;
    }
};

#include <iostream>
// ここに上記の DSU クラスの定義を貼り付けます

int main() {
    DSU uf(5);

    // 0と1を結合 (ACLの merge)
    if (uf.merge(0, 1)) {
        std::cout << "0と1を結合しました。" << std::endl;
    }

    // 2と3を結合
    uf.merge(2, 3);

    // 1と3を結合
    uf.merge(1, 3);

    // 0と2は同じ集合か？ (ACLの same)
    std::cout << "0と2は同じ集合か: " << (uf.same(0, 2) ? "Yes" : "No")
              << std::endl;

    // 集合{0, 1, 2, 3}のサイズ (ACLの size)
    std::cout << "要素0が属する集合のサイズ: " << uf.size(0) << std::endl;

    // 要素4の代表元 (ACLの leader)
    std::cout << "要素4の代表元: " << uf.leader(4)
              << std::endl;  // 4が出力されます

    return 0;
}