#ifndef LIMINE_BOOT_H
#define LIMINE_BOOT_H

#include "stdbool.h"
#include <include/limine.h>

struct limine_framebuffer *limine_get_framebuffer(void);
bool limine_base_revision_supported(void);

#endif
