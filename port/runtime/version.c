/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Which commit the program was built from (port/Makefile writes version.h). The words before it are for port/tools/build_page.py. */
#include "runtime.h"
#include "version.h"

static const char version[] = "ff8-3ds version:" PORT_VERSION;

const char *port_version(void) {
    return version + sizeof "ff8-3ds version:" - 1;
}
