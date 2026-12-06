#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <io.h>
#include <dos.h>
#include "env.h"
#include "log.h"

#define LOG_SIZE    16384   /* a run prints 2 to 4K */
#define LOG_LINE    1536    /* the longest print is the usage, 1.4K */
#define LOG_NAME    80

char __far log_buf[LOG_SIZE];
unsigned   log_len = 0;
int        log_full = 0;
char       log_line[LOG_LINE];
char       log_name[LOG_NAME] = "";
int        log_where = LOG_ALL;

int log_set_name(char *name) {
    if (!*name || strlen(name) >= LOG_NAME)
        return 0;
    strcpy(log_name, name);
    return 1;
}

int log_to(int where) {
    int old = log_where;

    log_where = where;
    return old;
}

int log_printf(char *fmt, ...) {
    va_list args;
    int     len;

    va_start(args, fmt);
    len = vsnprintf(log_line, LOG_LINE, fmt, args);
    va_end(args);
    if (len < 0)
        return len;
    if (len >= LOG_LINE)
        len = LOG_LINE - 1;
    if (log_where == LOG_ALL ||
        (log_where != LOG_FILE && (log_where == LOG_DETAIL) == (verbose != 0)))
        fputs(log_line, stdout);

    if (log_len + len <= LOG_SIZE) {
        _fmemcpy(log_buf + log_len, log_line, len);
        log_len += len;
    } else
        log_full = 1;
    return len;
}

/* At exit, after the sequence and the restore handlers */
void log_write(void) {
    FILE     *f;
    unsigned i;
    int      failed;

    f = fopen(log_name, "w");
    if (!f) {
        printf(" Log: can't create %s, not saved\n", log_name);
        return;
    }
    for (i = 0; i < log_len; i++)
        fputc(log_buf[i], f);
    if (log_full)
        fputs(" Log: full, the rest wasn't saved\n", f);
    failed = ferror(f);
    if (fclose(f) || failed)
        printf(" Log: writing %s failed, disk full?\n", log_name);
    else
        printf(" Log: %s\n", log_name);
}

/* The first free MDF000.TXT to MDF999.TXT */
int log_pick_name(void) {
    int i;

    for (i = 0; i < 1000; i++) {
        sprintf(log_name, "MDF%03d.TXT", i);
        if (access(log_name, 0) != 0)
            return 1;
    }
    log_name[0] = 0;
    return 0;
}

void log_start(int argc, char *argv[]) {
    struct dosdate_t date;
    struct dostime_t time;
    char             *blaster = getenv("BLASTER");
    int              i, old_log;

    if (!log_name[0] && !log_pick_name()) {
        log_printf(" Log: MDF000.TXT to MDF999.TXT all taken, not saved\n");
        return;
    }
    /* The file's name goes on screen at exit, once it's written */
    _dos_getdate(&date);
    _dos_gettime(&time);
    old_log = log_to(LOG_FILE);
    log_printf(" Log: %s, %04u-%02u-%02u %02u:%02u\n", log_name, date.year,
               date.month, date.day, time.hour, time.minute);
    log_printf(" Command: MDF");
    for (i = 1; i < argc; i++)
        log_printf(" %s", argv[i]);
    log_printf("\n");
    log_to(old_log);
    log_printf(" BLASTER=%s\n", blaster ? blaster : "(not set)");
    atexit(log_write);
}
