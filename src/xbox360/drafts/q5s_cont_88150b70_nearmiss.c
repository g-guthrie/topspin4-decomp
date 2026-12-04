/* nearmiss: 29 off; volatile register numbering and the (F - borrow_in) + borrow add operand order around the opaque days-in-month call (ts4_days_in_month_88150AB0) differ; perm_auto (170 candidates, 7 min) best 29. Odds improve once the caller (sret Ts4DateTime) is typed or a C++ Ts4DateTime operator- form is tried with the callee as a member. Check: fn_check_ltcg --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
typedef struct Ts4DateTime {
    int year; int month; int weekday; int day; int hour; int minute; int second; int msec;
} Ts4DateTime;
int ts4_days_in_month_88150AB0(const Ts4DateTime *d);
Ts4DateTime ts4_datetime_sub_88150B70(const Ts4DateTime *a, const Ts4DateTime *b)
{
    int year;
    int month = a->month;
    int weekday = a->weekday;
    int day = a->day;
    int hour = a->hour;
    int minute = a->minute;
    int second = a->second;
    int msec = a->msec;
    Ts4DateTime r;
    int borrow;
    int v;
    int c1, c2, c3, c4, c5; year = a->year;
    r.year = year;
    r.month = month;
    r.weekday = weekday;
    r.day = day;
    r.hour = hour;
    r.minute = minute;
    r.second = second;
    r.msec = msec;
    borrow = 0;
    v = msec - b->msec;
    if (v < 0) { v += 1000; borrow = -1; }
    r.msec = v;
    c1 = 0;
    v = second - b->second + borrow;
    if (v < 0) { v += 60; c1 = -1; }
    r.second = v;
    c2 = 0;
    v = minute - b->minute + c1;
    if (v < 0) { v += 60; c2 = -1; }
    r.minute = v;
    c3 = 0;
    v = hour - b->hour + c2;
    if (v < 0) { v += 24; c3 = -1; }
    r.hour = v;
    c4 = 0;
    v = day - b->day + c3;
    if (v < 0) { v += ts4_days_in_month_88150AB0(b); c4 = -1; }
    r.day = v;
    c5 = 0;
    v = month - b->month + c4;
    if (v < 0) { v += 12; c5 = -1; }
    r.month = v;
    r.year = year - b->year + c5;
    return r;
}
