/*
 * four_dice.c  (4 顆骰子)
 * 隨機擲 4 顆骰子並判定結果，由小到大排列是：
 *     BG(3點) < 4~11點 < 洗拔辣 < 一色
 * 按 'r' 或 'R' 可重擲，按 'q' 或 'Q' 結束。
 *
 * 依題目範例推出的判定規則：
 *   4 顆都相同（5555）             -> 一色(5-5-5-5)
 *   兩對（2332）                   -> 洗拔辣
 *   剛好一對，另外 2 顆不同點      -> 另外 2 顆的點數和就是點數
 *       （6263：一對 6，2+3 = 5 點；1525：一對 5，1+2 = 3 點 = BG）
 *   其他（三顆相同 5255、沒有對子 1235） -> 不算
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DICE 4

/* 判定結果並印出，例如「結果為5點」 */
static void print_result(const int d[DICE])
{
    int count[7] = {0};  /* count[點數] = 出現幾次，用 1~6 */
    int pairs = 0;       /* 有幾種點數剛好出現 2 次 */
    int pair_face = 0;   /* 成對的點數 */

    for (int i = 0; i < DICE; i++)
        count[d[i]]++;

    for (int face = 1; face <= 6; face++) {
        if (count[face] == 4) {
            printf("結果為一色(%d-%d-%d-%d)\n", face, face, face, face);
            return;
        }
        if (count[face] == 2) {
            pairs++;
            pair_face = face;
        }
    }

    if (pairs == 2) {
        printf("結果為洗拔辣\n");
    } else if (pairs == 1) {
        /* 剛好一對時，另外 2 顆一定不同點（否則就是兩對或三顆相同） */
        int points = 0;
        for (int i = 0; i < DICE; i++)
            if (d[i] != pair_face)
                points += d[i];
        if (points == 3)
            printf("結果為BG(3點)\n");
        else
            printf("結果為%d點\n", points);
    } else {
        printf("結果為不算\n");  /* 三顆相同或沒有對子 */
    }
}

int main(void)
{
    int d[DICE];
    char key = 'r';

    srand((unsigned)time(NULL));

    while (key == 'r' || key == 'R') {
        printf("骰子點數為：");
        for (int i = 0; i < DICE; i++) {
            d[i] = rand() % 6 + 1;  /* 1~6 */
            printf("%d ", d[i]);
        }
        printf("\n====================\n");
        print_result(d);

        /* 只接受 r/R/q/Q，其他按鍵就再問一次 */
        do {
            printf("按'r'或'R'可重擲，按'q'或'Q'結束：");
            if (scanf(" %c", &key) != 1)  /* 讀到檔案結尾就結束 */
                key = 'q';
        } while (key != 'r' && key != 'R' && key != 'q' && key != 'Q');
    }
    printf("結束\n");
    return 0;
}
