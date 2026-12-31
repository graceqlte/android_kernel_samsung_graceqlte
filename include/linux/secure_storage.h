#ifndef _LINUX_SECURE_STORAGE_H
#define _LINUX_SECURE_STORAGE_H

/* Put a symbol where the linker script gives it the address from ss_config. */
#ifdef CONFIG_TRUSTONIC_SECURE_STORAGE
#define __secure_storage(section)	__attribute__((__section__(section)))
#else
#define __secure_storage(section)
#endif

#endif
