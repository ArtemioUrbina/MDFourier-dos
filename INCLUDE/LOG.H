#ifndef LOG_H
#define LOG_H


/* Where log_printf text goes to */
#define LOG_ALL     0   /* screen and log */
#define LOG_DETAIL  1   /* log, the screen only with /V */
#define LOG_BRIEF   2   /* log, the screen only without /V */
#define LOG_FILE    3   /* log only */

/* Returns the previous one, to put back */
int log_to(int where);

/* 1 if the /L: name is valid */
int log_set_name(char *name);

/* Picks the file, logs the date and command line, prints BLASTER */
void log_start(int argc, char *argv[]);

/* As printf, to the screen and the log */
int log_printf(char *fmt, ...);

#endif
