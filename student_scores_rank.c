/*
 * student_scores_rank.c  (練習 2B)
 * 輸入 3 位同學的國文、英文、數學成績，計算每人總分與平均，
 * 再依成績（總分）由高到低排序輸出。
 * 限制：最多 3 次 scanf()，這裡只用 1 次。
 */
#include <stdio.h>

#define STUDENTS 3
#define SUBJECTS 3

int main(void)
{
    const char *subject_names[SUBJECTS] = {"國文", "英文", "數學"};
    int score[STUDENTS][SUBJECTS];  /* score[第幾位同學][第幾科] */
    int total[STUDENTS];
    int order[STUDENTS];            /* 排序後的名次 -> 原本是第幾位同學 */

    for (int i = 0; i < STUDENTS; i++) {
        total[i] = 0;
        order[i] = i;
        for (int j = 0; j < SUBJECTS; j++) {
            printf("請輸入第%d位同學的%s成績：", i + 1, subject_names[j]);
            if (scanf("%d", &score[i][j]) != 1) {  /* 唯一的 scanf */
                printf("輸入錯誤\n");
                return 1;
            }
            total[i] += score[i][j];
        }
    }

    /* 氣泡排序：依總分由高到低排列 order[]，成績陣列本身不動 */
    for (int i = 0; i < STUDENTS - 1; i++) {
        for (int j = 0; j < STUDENTS - 1 - i; j++) {
            if (total[order[j]] < total[order[j + 1]]) {
                int tmp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = tmp;
            }
        }
    }

    printf("=====================\n");
    for (int rank = 0; rank < STUDENTS; rank++) {
        int s = order[rank];
        /* 平均要先轉成 double 再除，否則整數除法會把小數去掉 */
        printf("%d. 第%d位同學：國文%d分，英文%d分，數學%d分，總分%d分，平均%.2f分\n",
               rank + 1, s + 1, score[s][0], score[s][1], score[s][2],
               total[s], (double)total[s] / SUBJECTS);
    }
    return 0;
}
