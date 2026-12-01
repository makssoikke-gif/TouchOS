/* Logic tests: calculator and 2048 (included directly to reach static functions). */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/app_tools.c"

static void keys(const char *seq)
{
    for (const char *p = seq; *p; p++) {
        char k[2] = { *p, 0 };
        const char *kk = k;
        if (*p == '*') kk = "\xC3\x97";
        if (*p == '/') kk = "\xC3\xB7";
        if (*p == '-') kk = "\xE2\x88\x92";
        if (*p == 'N') kk = "\xC2\xB1";
        if (*p == 'B') kk = "\xE2\x8C\xAB";
        cal_press(kk);
    }
}

static void check(const char *seq, const char *expect)
{
    cal_reset();
    keys(seq);
    char out[32];
    if (cal_typing && !cal_err) snprintf(out, sizeof out, "%s", cal_buf[0] ? cal_buf : "0");
    else cal_fmt(out, sizeof out, cal_cur);
    if (strcmp(out, expect)) { printf("FAIL %-14s got %-10s expected %s\n", seq, out, expect); exit(1); }
    printf("ok   %-14s = %s\n", seq, out);
}

int main(void)
{
    check("78*6=", "468");
    check("12+7=", "19");
    check("1/0=", "Error");
    check("1/3=", "0.33333333");
    check("0.1+0.2=", "0.3");
    check("5-8=", "-3");
    check("2*3+4=", "10");
    check("9N*2=", "-18");
    check("12B3+1=", "14");
    check("5+*3=", "15");
    check("50%", "0.5");
    check("1+2=*3=", "9");
    check("007", "7");
    check(".5", "0.5");
    check("999999999999*999999999999=", "Overflow");
    return 0;
}
