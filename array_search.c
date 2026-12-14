/*
 * array_search.c  (練習 1B)
 * 輸入最多 100 個整數存進 A[100]，輸入 -1 結束；
 * 再輸入一個整數 B，判斷 A 中是否有與 B 相同的值。
 * 只搜尋實際輸入的 A[0] ~ A[N-1]，不搜尋到 A[99]。
 */
#include <stdio.h>

#define MAX_N 100

int main(void)
{
    int A[MAX_N];
    int n = 0;      /* 實際輸入的個數 N */
    int value;
    int b;

    while (n < MAX_N) {
        printf("請輸入第%d個整數：", n + 1);
        if (scanf("%d", &value) != 1) {
            printf("輸入錯誤\n");
            return 1;
        }
        if (value == -1) {  /* -1 只是結束記號，不存進陣列 */
            break;
        }
        A[n] = value;
        n++;
    }

    printf("======================\n");
    printf("請輸入欲判斷的值：");
    if (scanf("%d", &b) != 1) {
        printf("輸入錯誤\n");
        return 1;
    }
    printf("======================\n");

    /* 迴圈上限是 n，不是 MAX_N，所以只會看 A[0] ~ A[n-1] */
    for (int i = 0; i < n; i++) {
        if (A[i] == b) {
            printf("%d為輸入的第%d個整數\n", b, i + 1);
            return 0;
        }
    }
    printf("%d不在剛剛輸入的值中\n", b);
    return 0;
}
