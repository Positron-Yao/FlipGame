#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

/*
 * 0    表示默认灭
 * 1    表示默认亮
 * -1   表示空位
 */

struct GameMatrix {
    vector<vector<int>> data;
    int rows, cols;

    GameMatrix () {}
    GameMatrix (vector<vector<int>> data): data(data) {
        rows = data.size();
        cols = data.front().size();
    }

    int get(int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return -1;    // 意思是界外都是-1,不赖
        else return data.at(r).at(c);
    }

    int& ref(int r, int c) {
        return data.at(r).at(c);
    }

    void shift(int c, int r) {
        if (get(r, c) >= 0) {
            ref(r, c) += 1;
            if (get(r-1, c) >= 0) ref(r-1, c) += 1;
            if (get(r+1, c) >= 0) ref(r+1, c) += 1;
            if (get(r, c-1) >= 0) ref(r, c-1) += 1;
            if (get(r, c+1) >= 0) ref(r, c+1) += 1;
        }
    }

    void show() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << get(i, j) << ", ";
            }
            cout << "\n";
        }
        cout << "\n";
    }

    bool is_win() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (get(i, j) % 2 == 0) return false;
            }
        }
        return true;
    }

};

class Game {
    public:
        GameMatrix mat;
        int series = 0;

        Game(GameMatrix gmat): mat(gmat) {}

        Game(vector<vector<int>> vec): mat(vec) {}

        void solve() {
            while ( series < pow(2, mat.cols * mat.rows) ) {
                // 检测序列是否能实现
                GameMatrix tmp(mat);
                int ts = series;
                // cout << "Series: " << ts << "\n";
                int pos = 0;
                do {
                    if (ts % 2 == 1) tmp.shift(pos % mat.rows, pos / mat.rows);
                    pos++;
                    ts /= 2;
                } while (ts != 0);
                // tmp.show();
                if (tmp.is_win()) {
                    // 格式化输出序列号
                    cout << "Series: " << series << "\n";
                    cout << "Solution: \n";
                    int res = series;
                    for (int i = 0; i < mat.rows; i++) {
                        for (int j = 0; j < mat.cols; j++) {
                            cout << res % 2 << ", ";
                            res /= 2;
                        }
                        cout << "\n";
                    }
                    cout << "Result: \n";
                    tmp.show();
                    return;
                } else {
                    series++;
                }
            }
            cout << "Series: " << series << "\n";
            cout << "Fail to find a solution.\n";
        }
};

int main() {
    Game g({
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
    });
    g.solve();
    return 0;
}
