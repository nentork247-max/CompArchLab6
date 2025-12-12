#ifndef HELLO1_H
#define HELLO1_H

#include <linux/ktime.h>
#include <linux/list.h>

void print_hello(void);

struct event {
    struct list_head list;
    ktime_t start;
    ktime_t end;
};

#endif
