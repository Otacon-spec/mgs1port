#include <stdarg.h>
#include <stdio.h>
#include "mgs_log.h"

static FILE *s_log;

static void log_v(const char *prefix, const char *fmt, va_list ap)
{
    va_list ap2;
    va_copy(ap2, ap);
    if (!s_log) s_log = fopen("mgs_pc.log", "w");
    if (prefix) fputs(prefix, stdout);
    vfprintf(stdout, fmt, ap);
    if (s_log) { if (prefix) fputs(prefix, s_log); vfprintf(s_log, fmt, ap2); fflush(s_log); }
    va_end(ap2);
}

void MGS_LogPrintf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt); log_v(NULL, fmt, ap); va_end(ap);
    fputc('\n', stdout); fflush(stdout);
    if (s_log) { fputc('\n', s_log); fflush(s_log); }
}

/* The game's printf/fprintf (mts streams) go to the log. */
int mgs_printf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt); log_v(NULL, fmt, ap); va_end(ap);
    fflush(stdout);
    return 0;
}

int mgs_fprintf(int stream, const char *fmt, ...)
{
    va_list ap;
    (void)stream;
    va_start(ap, fmt); log_v(NULL, fmt, ap); va_end(ap);
    fflush(stdout);
    return 0;
}

/* mts' console printf (DTL debug stream). */
int cprintf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt); log_v(NULL, fmt, ap); va_end(ap);
    fflush(stdout);
    return 0;
}
