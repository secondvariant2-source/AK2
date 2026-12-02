// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/slab.h>
static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "Number of Hello, world! messages to print");

struct hello_entry {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_events);

static void cleanup_events(void)
{
	struct hello_entry *entry, *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_events, list) {
		pr_info("Hello timestamp: %lld ns\n",
			(long long)ktime_to_ns(entry->timestamp));
		list_del(&entry->list);
		kfree(entry);
	}
}

static int __init hello_init(void)
{
	unsigned int i;

	if (count > 10) {
		pr_err("Count must not exceed 10 (got %u)\n", count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("Unusual count value: %u\n", count);

	for (i = 0; i < count; i++) {
		struct hello_entry *entry = kmalloc(sizeof(*entry), GFP_KERNEL);

		if (!entry) {
			cleanup_events();
			return -ENOMEM;
		}

		entry->timestamp = ktime_get();
		INIT_LIST_HEAD(&entry->list);
		list_add_tail(&entry->list, &hello_events);
		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	cleanup_events();
	pr_info("Goodbye, world!\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("ARM Linux kernel module with parameter, list_head, and ktime_get");
