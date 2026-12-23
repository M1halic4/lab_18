#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <locale.h>

struct point {
    float x;
    float y;
    char name;
};
typedef struct point Point;

int put_point(Point z);
float dist(Point z, Point w);
Point mid_point(Point z, Point w);
int get_quadrant(Point z);
int task1();
int task2();

int main() {

    setlocale(LC_ALL, "RUS");

    task1();
    task2();

    return 0;
}

int put_point(Point z) {
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
    return 0;
}

float dist(Point z, Point w) {
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point mid_point(Point z, Point w) {
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

int get_quadrant(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}

int task1() {
    Point a = (Point){ 1.f, 2.f, 'A' };
    Point b;
    b.name = 'B';
    b.x = 5;
    b.y = -3;

    put_point(a);
    put_point(b);

    Point p1, p2;
    printf("Введите имя и координаты x, y первой точки: ");
    scanf(" %c %f %f", &p1.name, &p1.x, &p1.y);
    printf("Введите имя и координаты x, y второй точки: ");
    scanf(" %c %f %f", &p2.name, &p2.x, &p2.y);

    printf("Расстояние: %.2f\n", dist(p1, p2));
    Point mid = mid_point(p1, p2);
    put_point(mid);
    printf("Четверть точки %c: %d\n\n", mid.name, get_quadrant(mid));
    return 0;
}

int task2() {
    struct tm* mytime;
    time_t t;
    t = time(NULL);
    mytime = localtime(&t);

    printf("Московское время %02d:%02d:%02d \n\n",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    const char* days[] = { "Воскресенье", "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота" };
    const char* months[] = { "января", "февраля", "марта", "апреля", "мая", "июня", "июля", "августа", "сентября", "октября", "ноября", "декабря" };
    const char* roman[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII" };
    int mdays[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int year = mytime->tm_year + 1900;
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) mdays[1] = 29;

    char str[200];

    sprintf(str, "День недели: %s", days[mytime->tm_wday]);
    printf("%s\n", str);

    sprintf(str, "%02d.%02d.%d", mytime->tm_mday, mytime->tm_mon + 1, year);
    printf("%s\n", str);

    sprintf(str, "%d %s", mytime->tm_mday, months[mytime->tm_mon]);
    printf("%s\n", str);

    sprintf(str, "сегодня %d-й день %d года", mytime->tm_yday + 1, year);
    printf("%s\n", str);

    int d_sun = (mytime->tm_wday == 0) ? 0 : (6 - mytime->tm_wday);
    int h_sun = (mytime->tm_wday == 0) ? 0 : (23 - mytime->tm_hour);
    sprintf(str, "до воскресенья %d дней и %d часов", d_sun, h_sun);
    printf("%s\n", str);

    int now_m = mytime->tm_hour * 60 + mytime->tm_min;
    int start_m = 8 * 60;
    sprintf(str, "с первой пары прошло %d часов %d минут", (now_m - start_m) / 60, (now_m - start_m) % 60);
    printf("%s\n", str);

    int m_left = 11 - mytime->tm_mon;
    int d_left = mdays[mytime->tm_mon] - mytime->tm_mday;
    sprintf(str, "до Нового года осталось %d месяцев и %d дней", m_left, d_left);
    printf("%s\n", str);

    int now_s = mytime->tm_hour * 3600 + mytime->tm_min * 60 + mytime->tm_sec;
    int end_s = 9 * 3600 + 35 * 60;
    sprintf(str, "до конца пары %d минут и %d секунд", (end_s - now_s) / 60, (end_s - now_s) % 60);
    printf("%s\n", str);

    sprintf(str, "до конца месяца %d дней, до конца года %d месяцев", d_left, m_left);
    printf("%s\n", str);

    sprintf(str, "%s %d", roman[mytime->tm_mon], year);
    printf("%s\n", str);

    const char* season = "Осень";
    int m = mytime->tm_mon + 1;
    if (m == 12 || m <= 2) season = "Зима";
    else if (m <= 5) season = "Весна";
    else if (m <= 8) season = "Лето";
    sprintf(str, "%s %02d", season, year % 100);
    printf("%s\n", str);

    int s_day = mytime->tm_mday;
    if (m == 1) s_day += 31;
    else if (m == 2) s_day += 62;
    sprintf(str, "идет %d день зимы/осени", s_day);
    printf("%s\n\n", str);

    char msg[100];
    char line[100];
    sprintf(msg, "Московское время %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    int len = (int)strlen(msg);
    int left = (80 - len) / 2;
    int right = 80 - len - left;

    for (int i = 0; i < 10; i++) {
        if (i == 0 || i == 9) {
            memset(line, '*', 80);
            line[80] = '\0';
        }
        else if (i == 4) {
            memset(line, '*', left);
            memcpy(line + left, msg, len);
            memset(line + left + len, '*', right);
            line[80] = '\0';
        }
        else {
            line[0] = '*';
            memset(line + 1, ' ', 78);
            line[79] = '*';
            line[80] = '\0';
        }
        printf("%s\n", line);
    }
    printf("\n");
    return 0;
}
