/*
 * Keep Samsung's secure storage away from a kernel it was not made for
 *
 * Its TrustZone driver reads init_task, GAFINFO and totalram_pages from the
 * memory of the kernel, at the addresses in SS_CONFIG. When it finds no valid
 * GAFINFO there, it tries again as if RAM started at 0x40000000. The Note7 has
 * nothing at that address, and TrustZone resets the phone.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */

#include <linux/err.h>
#include <linux/fs.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/sched.h>
#include <linux/string.h>

#include "public/mc_user.h"

#include "main.h"
#include "secure_storage.h"

#define SS_CONFIG	"/system/etc/secure_storage/ss_config"

/* Where aboot leaves the offset of a randomly placed kernel for TrustZone. */
#define SLIDE_PHYS	0x9D080000
#define SLIDE_MAGIC	0xCDEFCDEF

struct ss_config {
	u64 init_task;
	u64 gafinfo;
	u64 totalram_pages;
	u64 unused[8];
	u32 certificate;
	u8 signature[256];
} __packed;

extern char GAFINFO[];

static const struct mc_uuid_t ss_driver = {
	{ 0xff, 0xff, 0xff, 0xff, 0xd0, [15] = 0x04 }
};

static bool config_fits(void)
{
	const u32 *word = phys_to_virt(SLIDE_PHYS);
	u64 slide = word[0] == SLIDE_MAGIC ? word[1] : 0;
	struct ss_config config;
	struct file *file;
	int len;

	file = filp_open(SS_CONFIG, O_RDONLY, 0);
	if (IS_ERR(file))
		return false;
	len = kernel_read(file, 0, (char *)&config, sizeof(config));
	filp_close(file, NULL);

	return len == sizeof(config) &&
		PHYS_OFFSET == 0x80000000 &&
		config.init_task + slide == (u64)&init_task &&
		config.gafinfo + slide == (u64)GAFINFO &&
		config.totalram_pages + slide == (u64)&totalram_pages &&
		!memchr_inv(config.unused, 0, sizeof(config.unused));
}

bool secure_storage_may_open(const struct mc_uuid_t *uuid)
{
	if (memcmp(uuid, &ss_driver, sizeof(ss_driver)))
		return true;

	if (IS_ENABLED(CONFIG_TRUSTONIC_SECURE_STORAGE) && config_fits())
		return true;

	pr_err_once("secure storage: %s is not for this kernel, not starting it\n",
		    SS_CONFIG);
	return false;
}
