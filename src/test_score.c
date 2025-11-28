// test_score.c
#include <assert.h>
#include <stdio.h>
#include "score.h"

// 小さなアサート補助（失敗時に値を出したいとき用）
#define ASSERT_EQ_INT(expected, actual) do {                     \
    int _e = (expected);                                         \
    int _a = (actual);                                           \
    if (_e != _a) {                                              \
        fprintf(stderr, "ASSERT_EQ_INT failed: expected=%d, actual=%d\n", _e, _a); \
        assert(_e == _a);                                        \
    }                                                            \
} while (0)

// ---- calcAverageScore のテスト ----

// 基本: 5要素・平均が整数小数切り捨てになること
void test_calcAverageScore_basic() {
    int a[5] = { 70, 80, 90, 60, 50 }; // 合計350
    // 350 / 5 = 70
    ASSERT_EQ_INT(70, calcAverageScore(5, a));
}

// ここが「赤」にしたい重要テスト：size をちゃんと使っているか
void test_calcAverageScore_uses_size() {
    // 先頭3つだけ有効。残り2つはダミー値（非0）にして“使ったかどうか”を検知
    int a[5] = { 10, 20, 30, 9999, 9999 };
    // 正しい実装なら (10 + 20 + 30) / 3 = 20
    // バグ実装だと (10 + 20 + 30 + 9999 + 9999) / 3 で異常値になり失敗
    ASSERT_EQ_INT(20, calcAverageScore(3, a));
}

// 端数の丸め（切り捨て）確認
void test_calcAverageScore_truncation() {
    int a[4] = { 1, 2, 3, 4 }; // 合計10
    // 10 / 4 = 2（整数除算で切り捨て）
    ASSERT_EQ_INT(2, calcAverageScore(4, a));
}

// ---- getMaxScoreIndex のテスト ----

// 基本: 最大要素のインデックス
void test_getMaxScoreIndex_basic() {
    int a[5] = { 5, 9, 3, 9, 1 };
    // 同値最大が複数ある場合は“最初のインデックス”を返す仕様でよいか、ここで決める
    ASSERT_EQ_INT(1, getMaxScoreIndex(5, a));
}

// 負数を含むケース
void test_getMaxScoreIndex_negative() {
    int a[4] = { -10, -5, -20, -5 };
    ASSERT_EQ_INT(1, getMaxScoreIndex(4, a));
}

// 要素1個
void test_getMaxScoreIndex_singleton() {
    int a[1] = { 42 };
    ASSERT_EQ_INT(0, getMaxScoreIndex(1, a));
}

// ---- getMinScoreIndex のテスト ----

// 基本: 最小要素のインデックス
void test_getMinScoreIndex_basic() {
    int a[5] = { 5, 9, 3, 9, 1 };
    ASSERT_EQ_INT(4, getMinScoreIndex(5, a));
}

// 負数を含むケース
void test_getMinScoreIndex_negative() {
    int a[4] = { -10, -5, -20, -5 };
    ASSERT_EQ_INT(2, getMinScoreIndex(4, a));
}

// 要素1個
void test_getMinScoreIndex_singleton() {
    int a[1] = { 42 };
    ASSERT_EQ_INT(0, getMinScoreIndex(1, a));
}

int main(void) {
    // --- average ---
    test_calcAverageScore_basic();
    test_calcAverageScore_uses_size();      // ← 現在の score.c（バグあり）ではここで失敗する想定
    test_calcAverageScore_truncation();

    // --- max ---
    test_getMaxScoreIndex_basic();
    test_getMaxScoreIndex_negative();
    test_getMaxScoreIndex_singleton();

    // --- min ---
    test_getMinScoreIndex_basic();
    test_getMinScoreIndex_negative();
    test_getMinScoreIndex_singleton();

    printf("All tests passed.\n");
    return 0;
}
