#ifndef KPRINTF_H
#define KPRINTF_H

// GCC typechecks the format's string against the args like in "printf"
__attribute__((format(printf, 1, 2))) void kprintf(const char *fmt, ...);

#endif
