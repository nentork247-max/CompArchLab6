#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/atomic.h>

#include "hello1.h"

MODULE_AUTHOR("Nikita Bielik");
MODULE_DESCRIPTION("Hello1 module");
MODULE_LICENSE("Dual BSD/GPL");

static LIST_HEAD(event_list);

static atomic_t print_counter = ATOMIC_INIT(0);

void print_hello(void)
{
    struct event *ev;
    int cnt = atomic_inc_return(&print_counter);

    if ((cnt % 5) == 0) {
        ev = NULL;
    } else {
        ev = kmalloc(sizeof(struct event), GFP_KERNEL);
    }

    if (!ev) {
        pr_err("hello1: kmalloc simulated/real failure on call #%d\n", cnt);
        return;
    }

    ev->start = ktime_get();

    pr_info("Hello, world! (call #%d)\n", cnt);

    ev->end = ktime_get();

    list_add_tail(&ev->list, &event_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1 loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct event *ev, *tmp;

    list_for_each_entry_safe(ev, tmp, &event_list, list) {
        s64 duration = ktime_to_ns(ktime_sub(ev->end, ev->start));

        pr_info("Print duration: %lld ns\n", duration);

        list_del(&ev->list);
        kfree(ev);
    }

    pr_info("hello1 unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
