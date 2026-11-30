/*
 * phone_book_last5.c  (練習題 [1/1])
 * 每次輸入一筆「姓名」與「電話」，然後顯示最後 5 筆紀錄，
 * 較晚的紀錄排在後面；輸入 N 結束。
 * 限制：宣告時只能宣告 5 筆，所以用 Name[5][64] 與 Phone[5][64]。
 */
#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 5
#define LEN 64

int main(void)
{
    char Name[MAX_RECORDS][LEN];
    char Phone[MAX_RECORDS][LEN];
    int count = 0;      /* 目前存了幾筆（最多 5） */
    char again;

    do {
        /* 已經存滿 5 筆：全部往前移一格，丟掉最舊的，空出最後一格給新資料 */
        if (count == MAX_RECORDS) {
            for (int i = 0; i < MAX_RECORDS - 1; i++) {
                strcpy(Name[i], Name[i + 1]);
                strcpy(Phone[i], Phone[i + 1]);
            }
            count--;
        }

        printf("請輸入姓名：");
        if (scanf("%63s", Name[count]) != 1) {
            printf("輸入錯誤\n");
            return 1;
        }
        printf("請輸入電話：");
        if (scanf("%63s", Phone[count]) != 1) {
            printf("輸入錯誤\n");
            return 1;
        }
        count++;

        /* 由舊到新印出，較晚的紀錄在後面 */
        for (int i = 0; i < count; i++) {
            printf("%s    %s\n", Name[i], Phone[i]);
        }
        printf("====================\n");

        printf("是否繼續輸入(Y/N)？");
        if (scanf(" %c", &again) != 1) {  /* 前面的空白會跳過上一行留下的換行 */
            break;
        }
    } while (again == 'Y' || again == 'y');

    return 0;
}
