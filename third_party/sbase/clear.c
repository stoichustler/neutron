/* See LICENSE file for copyright and license details. */
#include <stdio.h>
#include <unistd.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s\n", argv0);
}

int
main(int argc, char *argv[])
{
	ARGBEGIN {
	default:
		usage();
	} ARGEND

	if (argc)
		usage();

	/* home cursor, clear screen, clear scrollback */
	fputs("\033[H\033[2J\033[3J", stdout);

	return fshut(stdout, "<stdout>");
}
