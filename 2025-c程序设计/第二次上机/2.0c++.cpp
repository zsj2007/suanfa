// 反转 list 中 [m, n] 这一段（1-indexed）
void reverseBetween(list<int>& L, int m, int n) {
    auto it = L.begin();
    advance(it, m - 1);          // it 指向第 m 个

    auto start = it;             // 保存第 m 个的位置

    // 把 [m, n] 这一段剪下来
    list<int> segment;
    auto end = it;
    advance(end, n - m + 1);     // end 指向第 n+1 个
    segment.splice(segment.begin(), L, it, end);

    // 反转这一小段
    segment.reverse();

    // 贴回原位
    L.splice(start, segment);
}