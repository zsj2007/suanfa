#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

struct Model {
    int r;                // 推理评分
    int s;                // 模型参数量
    string n;             // 模型名称
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> m;

    vector<Model> models(m);
    for (int i = 0; i < m; i++) {
        cin >> models[i].r >> models[i].s >> models[i].n;
    }

    // std::sort + Lambda，三关键字排序
    sort(models.begin(), models.end(), [](const Model& a, const Model& b) {
        // 1️⃣ 第一关键字：r 降序
        if (a.r != b.r) return a.r > b.r;
        // 2️⃣ 第二关键字：s 升序
        if (a.s != b.s) return a.s < b.s;
        // 3️⃣ 第三关键字：n 字典序升序
        return a.n < b.n;
    });

    for (const auto& model : models) {
        cout << model.n << '\n';
    }

    return 0;
}