#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <time.h>

struct point {
    float x;
    float y;
    char name;
};
typedef struct point Point;

void put_point(Point z);
float dist(Point z, Point w);
Point midpoint(Point a, Point b);
int quadrant(Point p);

const char* month_name(int m);
const char* weekday_name(int w);
const char* roman_month(int m);
int days_in_month(int y, int m);
int is_leap(int y);
const char* season_name(int m);
int day_of_season(const struct tm* t);
char* make_time_report(const struct tm* t, char* out);
char* center_line(char* out, const char* text, int width);

#define MAX_FLIGHTS 10

typedef struct {
    char no[20];
    char dep[10]; 
    char arr[10]; 
    char direction[50];
    char plane[30]; 
    double distance; 
} 
Flight;

int time_to_minutes(const char* t);
double flight_duration_hours(const Flight* f);
double flight_speed(const Flight* f);
int find_max_speed_index(const Flight* arr, int n);
void print_flight(const Flight* f, double speed);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    Point a, b;

    printf("введите точку a: ");
    scanf("%f %f %c", &a.x, &a.y, &a.name);

    printf("введите точку b: ");
    scanf("%f %f %c", &b.x, &b.y, &b.name);

    printf("\nточки:\n");
    put_point(a);
    printf("\n");
    put_point(b);
    printf("\n\n");

    float d = dist(a, b);
    printf("рассто€ние между точками: %.4f\n", d);

    Point mid = midpoint(a, b);
    printf("середина отрезка: ");
    put_point(mid);
    printf("\n");

    int qa = quadrant(a);
    int qb = quadrant(b);

    printf("точка %c находитс€ в четверти: %d\n", a.name, qa);
    printf("точка %c находитс€ в четверти: %d\n", b.name, qb);

    // задание 2

    time_t t = time(NULL);
    struct tm* mytime = localtime(&t);

    printf("%02d:%02d:%02d\n\n",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    char report[4096];
    make_time_report(mytime, report);
    printf("%s", report);

    // 2.3
    printf("\nокно (80 символов, 10 строк):\n");

    char line[200];
    char centered[200];

    for (int row = 0; row < 10; row++)
    {
        if (row == 0 || row == 9)
        {
            for (int i = 0; i < 80; i++) putchar('*');
            putchar('\n');
            continue;
        }

        line[0] = '\0';

        if (row == 1)
        {
            sprintf(line, "текущее врем€: %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
        }

        else if (row == 2)
        {
            sprintf(line, "дата: %02d.%02d.%04d", mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900);
        }

        else if (row == 3)
        {
            sprintf(line, "день недели: %s", weekday_name(mytime->tm_wday));
        }

        center_line(centered, line, 80);
        printf("%s\n", centered);
    }

    // задание 3, вариант 18

    int n;
    printf("введите количество рейсов (5..10): ");
    scanf("%d", &n);

    if (n < 5 || n > 10)
    {
        printf("должно быть от 5 до 10 записей.\n");
        return 1;
    }

    Flight flights[MAX_FLIGHTS];

    for (int i = 0; i < n; i++)
    {
        printf("\nрейс %d:\n", i + 1);

        printf("нет авиарейса: ");
        scanf("%19s", flights[i].no);

        printf("врем€ вылета: ");
        scanf("%9s", flights[i].dep);

        printf("врем€ прилета: ");
        scanf("%9s", flights[i].arr);

        printf("направление: ");
        scanf("%49s", flights[i].direction);

        printf("марка самолета: ");
        scanf("%29s", flights[i].plane);

        printf("рассто€ние: ");
        scanf("%lf", &flights[i].distance);
    }

    printf("\nвведЄнные рейсы:\n");

    for (int i = 0; i < n; i++)
    {
        double sp = flight_speed(&flights[i]);
        print_flight(&flights[i], sp);
    }

    int idx = find_max_speed_index(flights, n);
    double max_speed = flight_speed(&flights[idx]);

    printf("\nрейс с максимальной скоростью:\n");
    print_flight(&flights[idx], max_speed);

    return 0;
}

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    float dx = z.x - w.x;
    float dy = z.y - w.y;
    return sqrtf(dx * dx + dy * dy);
}

Point midpoint(Point a, Point b)
{
    Point m;
    m.x = (a.x + b.x) / 2.0f;
    m.y = (a.y + b.y) / 2.0f;
    m.name = 'M';
    return m;
}

int quadrant(Point p)
{
    if (p.x > 0 && p.y > 0) return 1;
    if (p.x < 0 && p.y > 0) return 2;
    if (p.x < 0 && p.y < 0) return 3;
    if (p.x > 0 && p.y < 0) return 4;
    return 0;
}


const char* month_name(int m)
{
    static const char* names[] = 
    {
        "€нвар€", "феврал€", "марта", "апрел€", "ма€", "июн€", "июл€", "августа", "сент€бр€", "окт€бр€", "но€бр€", "декабр€"
    };

    if (m < 0 || m > 11)
    {
        return "";
    }

    return names[m];
}

const char* weekday_name(int w)
{
    static const char* names[] = 
    {
        "воскресенье", "понедельник", "вторник", "среда", "четверг", "п€тница", "суббота"
    };

    if (w < 0 || w > 6)
    {
        return "";
    }

    return names[w];
}

const char* roman_month(int m)
{
    static const char* rom[] = 
    {
        "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII"
    };

    if (m < 0 || m > 11)
    {
        return "";
    }

    return rom[m];
}

int is_leap(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int days_in_month(int y, int m)
{
    static const int days[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    if (m < 0 || m > 11)
    {
        return 0;
    }

    int d = days[m];
    if (m == 1 && is_leap(y)) d = 29;
    return d;
}

const char* season_name(int m)
{
    if (m == 11 || m == 0 || m == 1)
    {
        return "зима";
    }

    if (m >= 2 && m <= 4)
    {
        return "весна";
    }

    if (m >= 5 && m <= 7)
    {
        return "лето";
    }

    return "осень";
}

int day_of_season(const struct tm* t)
{
    int year = t->tm_year + 1900;
    int mon = t->tm_mon;

    int start;
    if (mon == 11 || mon == 0 || mon == 1) start = 11;
    else if (mon >= 2 && mon <= 4) start = 2;
    else if (mon >= 5 && mon <= 7) start = 5;
    else start = 8;

    int total = 0;
    int m = start;

    while (m != mon)
    {
        total += days_in_month(year, m);
        m = (m + 1) % 12;
    }

    total += t->tm_mday;
    return total;
}

char* make_time_report(const struct tm* t, char* out)
{
    out[0] = '\0';

    int year = t->tm_year + 1900;
    int mon = t->tm_mon;
    int wday = t->tm_wday;

    sprintf(out + strlen(out), "1) день недели: %s\n", weekday_name(wday));

    sprintf(out + strlen(out), "2) дата: %02d.%02d.%04d\n", t->tm_mday, mon + 1, year);

    sprintf(out + strlen(out), "3) день и мес€ц: %d %s\n", t->tm_mday, month_name(mon));

    sprintf(out + strlen(out), "4) сегодн€ %d-й день %d года\n", t->tm_yday + 1, year);

    int days_to_sun = (7 - wday) % 7;
    if (days_to_sun == 0 && (t->tm_hour || t->tm_min || t->tm_sec))
    {
        days_to_sun = 7;
    }

    int hours_to_sun = 24 - t->tm_hour;
    if (hours_to_sun == 24)
    {
        hours_to_sun = 0;
    }

    sprintf(out + strlen(out), "5) до воскресень€ %d дней и %d часов\n", days_to_sun, hours_to_sun);

    int now_min = t->tm_hour * 60 + t->tm_min;
    int first_min = 9 * 60;
    int passed = now_min - first_min;
    if (passed < 0) passed += 24 * 60;

    sprintf(out + strlen(out), "6) с первой пары прошло %d часов %d минут\n", passed / 60, passed % 60);

    int total_days = is_leap(year) ? 366 : 365;
    int doy = t->tm_yday + 1;
    int days_left = total_days - doy;

    int months_left = days_left / 30;
    int days_rest = days_left % 30;

    sprintf(out + strlen(out), "7) до Ќового года осталось %d мес€цев и %d дней\n", months_left, days_rest);

    int pair_end_min = 10 * 60 + 30;
    int now_sec = t->tm_hour * 3600 + t->tm_min * 60 + t->tm_sec;
    int left_sec = pair_end_min * 60 - now_sec;
    if (left_sec < 0) left_sec = 0;

    sprintf(out + strlen(out), "8) до конца пары %d минут и %d секунд\n", left_sec / 60, left_sec % 60);

    int dim = days_in_month(year, mon);
    int days_to_month_end = dim - t->tm_mday;
    int months_to_year_end = 12 - (mon + 1);

    sprintf(out + strlen(out), "9) до конца мес€ца %d дней, до конца года %d мес€цев\n", days_to_month_end, months_to_year_end);

    sprintf(out + strlen(out), "10) мес€ц и год: %s %d\n", roman_month(mon), year);

    sprintf(out + strlen(out), "11) врем€ года: %s, год: %02d\n", season_name(mon), year % 100);

    sprintf(out + strlen(out), "12) идЄт %d-й день %s\n", day_of_season(t), season_name(mon));

    return out;
}

char* center_line(char* out, const char* text, int width)
{
    int len = (int)strlen(text);
    int left = (width - len) / 2;
    if (left < 0) left = 0;

    int right = width - len - left;
    if (right < 0) right = 0;

    int pos = 0;
    for (int i = 0; i < left; i++) out[pos++] = '*';
    strcpy(out + pos, text);
    pos += len;
    for (int i = 0; i < right; i++) out[pos++] = '*';
    out[pos] = '\0';

    return out;
}

int time_to_minutes(const char* t)
{
    int h = 0, m = 0;
    sscanf(t, "%d:%d", &h, &m);
    return h * 60 + m;
}

double flight_duration_hours(const Flight* f)
{
    int dep = time_to_minutes(f->dep);
    int arr = time_to_minutes(f->arr);

    int diff = arr - dep;
    if (diff <= 0) diff += 24 * 60;

    return diff / 60.0;
}

double flight_speed(const Flight* f)
{
    double dur = flight_duration_hours(f);
    if (dur <= 0.0) return 0.0;
    return f->distance / dur;
}

int find_max_speed_index(const Flight* arr, int n)
{
    int best = 0;
    double best_speed = flight_speed(&arr[0]);

    for (int i = 1; i < n; i++)
    {
        double sp = flight_speed(&arr[i]);
        if (sp > best_speed)
        {
            best_speed = sp;
            best = i;
        }
    }

    return best;
}

void print_flight(const Flight* f, double speed)
{
    printf("є %-10s | %s -> %s | %-20s | %-15s | %8.2lf км | скорость %8.2lf км/ч\n", f->no, f->dep, f->arr, f->direction, f->plane, f->distance, speed);
}