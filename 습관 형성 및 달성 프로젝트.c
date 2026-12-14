/*
 * 습관 형성 및 달성 프로그램 (습관 1개, 1차원 배열 버전)
 * 기능: 하루 목표 설정 / 실천 여부 체크 / 연속 달성 일수 / 달성률 표시
 */
#include <stdio.h>

#define MAX_DAYS 30

char habit[50];            /* 목표(습관) 이름: 문자열 */
int  record[MAX_DAYS];     /* 일별 기록: 0 미체크, 1 달성, 2 실패 */
int  today = 0;            /* 현재 일차 (0부터 시작, 화면에는 +1 표시) */
int  hasHabit = 0;         /* 목표가 설정되었는지 (0: 없음, 1: 있음) */

/* 연속 달성 일수 (오늘 미체크면 어제부터 센다) */
int calcStreak(void)
{
    int d = today, streak = 0;

    if (record[d] == 0)
        d--;
    while (d >= 0 && record[d] == 1) {
        streak++;
        d--;
    }
    return streak;
}

/* 오늘 실천 여부 체크 */
void checkToday(void)
{
    int ans;

    if (hasHabit == 0) {
        printf("먼저 목표를 설정하세요.\n");
        return;
    }
    do {
        printf("[%d일차] '%s' 했나요? (1: 했음, 0: 못했음) >> ", today + 1, habit);
        if (scanf("%d", &ans) != 1) {   /* 숫자가 아니면 버리고 재입력 */
            scanf("%*s");
            ans = -1;
        }
    } while (ans != 0 && ans != 1);

    record[today] = (ans == 1) ? 1 : 2;
    printf("저장되었습니다.\n");
}

/* 연속 달성 일수 + 달성률 표시 */
void showStatus(void)
{
    int d, done = 0, total = 0, k;
    double rate;

    if (hasHabit == 0) {
        printf("설정된 목표가 없습니다.\n");
        return;
    }
    for (d = 0; d <= today; d++) {      /* 체크한 날만 집계 */
        if (record[d] != 0)
            total++;
        if (record[d] == 1)
            done++;
    }
    rate = (total == 0) ? 0 : (double)done / total * 100;

    printf("\n===== '%s' 현황 (%d일차) =====\n", habit, today + 1);
    printf("연속 달성: %d일\n", calcStreak());
    printf("달성률   : [");
    for (k = 0; k < 10; k++)
        printf(k < (int)(rate / 10) ? "#" : "-");
    printf("] %.1f%% (%d/%d일)\n", rate, done, total);
}

int main(void)
{
    int menu;

    do {
        printf("\n===== 습관 형성 프로그램 [%d일차] =====\n", today + 1);
        printf("1.목표 설정  2.오늘 체크  3.현황 보기  4.다음 날  0.종료\n선택 >> ");
        if (scanf("%d", &menu) != 1) {
            scanf("%*s");
            menu = -1;
        }

        switch (menu) {
        case 1:
            printf("하루 목표 (예: 물 2L 마시기): ");
            scanf(" %49[^\n]", habit);
            hasHabit = 1;
            break;
        case 2: checkToday(); break;
        case 3: showStatus(); break;
        case 4:
            if (today + 1 < MAX_DAYS)
                today++;
            else
                printf("최대 %d일까지만 기록할 수 있어요.\n", MAX_DAYS);
            break;
        case 0: printf("오늘도 수고했어요!\n"); break;
        default: printf("잘못된 입력입니다.\n");
        }
    } while (menu != 0);

    return 0;
}
