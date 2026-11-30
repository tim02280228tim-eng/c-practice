/*
 * student_scores_query.c  (練習 2A)
 * 用二維陣列存 3 位同學的國文、英文、數學成績，
 * 再輸入 N (1~3)，印出第 N 位同學的各科成績。
 * 限制：最多 4 次 scanf()，這裡只用 2 次。
 */
#include <stdio.h>

#define STUDENTS 3
#define SUBJECTS 3

int main(void)
{
    const char *subject_names[SUBJECTS] = {"國文", "英文", "數學"};
    int score[STUDENTS][SUBJECTS];  /* score[第幾位同學][第幾科] */
    int n;

    /* 兩層迴圈走過整個二維陣列，所以只需要一個 scanf (第 1 次) */
    for (int i = 0; i < STUDENTS; i++) {
        for (int j = 0; j < SUBJECTS; j++) {
            printf("請輸入第%d位同學的%s成績：", i + 1, subject_names[j]);
            if (scanf("%d", &score[i][j]) != 1) {
                printf("輸入錯誤\n");
                return 1;
            }
        }
    }

    printf("====================\n");
    printf("請輸入欲判斷的同學：");
    if (scanf("%d", &n) != 1 || n < 1 || n > STUDENTS) {  /* 第 2 次 scanf */
        printf("輸入錯誤\n");
        return 1;
    }
    printf("====================\n");

    /* 陣列索引從 0 開始，第 N 位同學在 score[n - 1] */
    printf("第%d位同學的成績為：國文%d分，英文%d分，數學%d分\n",
           n, score[n - 1][0], score[n - 1][1], score[n - 1][2]);
    return 0;
}
