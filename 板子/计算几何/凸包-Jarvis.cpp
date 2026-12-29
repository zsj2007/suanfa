// 输入：任意排列的点集 p
// 输出：逆时针排列的凸包顶点
// 不保留边上的中间共线点
// h 为凸包顶点数
// 时间复杂度：O(nh)
// 额外空间复杂度：O(h)

vector<Point> jarvis(const vector<Point>& p)
{
    int n = p.size();

    if (n <= 1)
        return p;

    // 1. 找到最低最左的点
    int st = 0;

    for (int i = 1; i < n; i++)
    {
        if (p[i].y < p[st].y ||
           (p[i].y == p[st].y && p[i].x < p[st].x))
        {
            st = i;
        }
    }

    vector<Point> hull;

    int cur = st; // 当前凸包顶点

    do
    {
        hull.push_back(p[cur]);

        int nxt = -1; // 下一个凸包顶点的候选编号

        // 2. 遍历所有点，寻找下一条凸包边
        for (int i = 0; i < n; i++)
        {
            // 排除当前点及其重复点
            if (p[i] == p[cur])
                continue;

            if (nxt == -1)
            {
                nxt = i;
                continue;
            }

            auto c = cross(p[cur], p[nxt], p[i]);

            // 出现右侧的点，更新候选点
            if (c < 0)
                nxt = i;

            // 共线时选择距离更远的点
            else if (c == 0 &&
                     dis2(p[cur], p[i]) >
                     dis2(p[cur], p[nxt]))
            {
                nxt = i;
            }
        }

        // 所有点均重合
        if (nxt == -1)
            break;

        cur = nxt;

    } while (!(p[cur] == p[st]));

    return hull;
}