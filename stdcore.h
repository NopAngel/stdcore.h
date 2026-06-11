/*
 *  stdcore.h: a minimalist and 
 *            compact alternative to stdio.h
 *
 *   by: <NopAngel>/angel¿
 */

#ifndef STDCORE_H
#define STDCORE_H

typedef unsigned long  size_t;
typedef long           ssize_t;
typedef unsigned char  uint8_t;
typedef unsigned int   uint32_t;
typedef unsigned long  uint64_t;

#define NULL ((void*)0)
#define EOF  (-1)

typedef __builtin_va_list va_list;
#define va_start(v, l)   __builtin_va_start(v, l)
#define va_end(v)         __builtin_va_end(v)
#define va_arg(v, t)     __builtin_va_arg(v, t)

#define stdout (&_stdout)
#define stderr (&_stderr)


#define IO_BUF_SIZE 4096


/*SYS DEFINES*/
#define SYS_READ    0
#define SYS_WRITE   1
#define SYS_OPEN    2
#define SYS_CLOSE   3


typedef struct io_file {
    int fd;
    char buf[IO_BUF_SIZE];
    size_t pos;
} STR_FILE;


/* _syscall3: 
 * makes the call to syscall 3 (SYS_CLOSE) */
static inline long _syscall3(long num, long a1, long a2, long a3) {
    long ret;
    __asm__ __volatile__ (
        "syscall"
        : "=a" (ret)
        : "a" (num), "D" (a1), "S" (a2), "d" (a3)
        : "rcx", "r11", "memory"
    );
    return ret;
}

static STR_FILE _stdout = { .fd = 1, .pos = 0 };
static STR_FILE _stderr = { .fd = 2, .pos = 0 };


/* _base_ */
static inline void io_flush(STR_FILE *f) {
    if (f->pos > 0) {
        _syscall3(SYS_WRITE, f->fd, (long)f->buf, f->pos);
        f->pos = 0;
    }
}


/* _base_ */
static inline void io_putc(int c, STR_FILE *f) {
    if (f->pos >= IO_BUF_SIZE) io_flush(f);
    f->buf[f->pos++] = (char)c;
}


/* _base_ */
static void io_puts(STR_FILE *f, const char *s) {
    if (!s) s = "(null)";
    while (*s) io_putc(*s++, f);
}

/* vfprintf: 
 * write formatted text directly into an output stream */
static void vfprintf(STR_FILE *f, const char *fmt, va_list ap) {
    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            io_putc(*p, f);
            continue;
        }
        switch (*++p) {
            case 's': 
                io_puts(f, va_arg(ap, char *)); 
                break;
            case 'd': {
                long n = va_arg(ap, int);
                char tmp[32]; int i = 0;
                if (n == 0) io_putc('0', f);
                if (n < 0) { io_putc('-', f); n = -n; }
                while (n > 0) { tmp[i++] = (n % 10) + '0'; n /= 10; }
                while (i--) io_putc(tmp[i], f);
                break;
            }
            case 'c': 
                io_putc(va_arg(ap, int), f); 
                break;
            case 'x': {
                unsigned long x = va_arg(ap, unsigned long);
                char h[16]; int j = 0;
                if (x == 0) io_putc('0', f);
                while (x > 0) {
                    int r = x % 16;
                    h[j++] = (r < 10) ? (r + '0') : (r - 10 + 'a');
                    x /= 16;
                }
                while (j--) io_putc(h[j], f);
                break;
            }
            default: io_putc(*p, f);
        }
    }
    io_flush(f);
}

/* printf: 
 * show a message */
static inline void printf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stdout, fmt, ap);
    va_end(ap);
}

#endif 
/* 
end ...
*/
