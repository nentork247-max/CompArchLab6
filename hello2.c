#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/kernel.h>

#include "hello1.h"

MODULE_AUTHOR("Nikita Bielik");
MODULE_DESCRIPTION("Hello2 module");
MODULE_LICENSE("Dual BSD/GPL");

static uint count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "Number of hello prints");

static int __init hello2_init(void)
{
    int i;

    if (count == 0 || (count >= 5 && count <= 10)) {
        pr_warn("hello2: Warning: invalid count value, continuing (count=%u)\n", count);
    }

    BUG_ON(count > 10);

    for (i = 0; i < count; i++)
        print_hello();

    pr_info("hello2 loaded\n");
    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2 unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
