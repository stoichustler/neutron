/* See LICENSE file for copyright and license details. */
#include <sys/stat.h>

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

struct ent {
	char *name;
	int dir;
};

struct seen {
	dev_t dev;
	ino_t ino;
};

static int aflag;
static int dflag;
static int uflag;
static int maxdepth = -1;
static int ndirs;
static int nfiles;
static struct seen *seen;
static size_t nseen;

static int
ncmp(const void *a, const void *b)
{
	return strcmp(((const struct ent *)a)->name,
	              ((const struct ent *)b)->name);
}

static int
path_tail(const char *path, const char *suf)
{
	size_t n, m;

	n = strlen(path);
	m = strlen(suf);
	if (n < m || strcmp(path + n - m, suf))
		return 0;
	return n == m || path[n - m - 1] == '/';
}

/*
 * Fuchsia hub-v2 capability dirs (exec/expose, exec/in, …).
 * readdir/open on them can block, and expose often contains nested "hub".
 */
static int
skip_walk(const char *path)
{
	if (uflag)
		return 0;
	return path_tail(path, "exec/expose") ||
	       path_tail(path, "exec/in") ||
	       path_tail(path, "exec/out") ||
	       path_tail(path, "exec/ns") ||
	       path_tail(path, "resolved/expose") ||
	       path_tail(path, "resolved/use");
}

static int
already_seen(dev_t dev, ino_t ino)
{
	size_t i;

	if (!ino)
		return 0;
	for (i = 0; i < nseen; i++)
		if (seen[i].dev == dev && seen[i].ino == ino)
			return 1;
	seen = ereallocarray(seen, nseen + 1, sizeof(*seen));
	seen[nseen].dev = dev;
	seen[nseen].ino = ino;
	nseen++;
	return 0;
}

static void
walk(const char *path, const char *prefix, int depth)
{
	DIR *dp;
	struct dirent *de;
	struct ent *ents = NULL;
	struct stat st;
	char child[PATH_MAX], nprefix[PATH_MAX];
	size_t n = 0, i;
	int last;

	if (maxdepth >= 0 && depth > maxdepth)
		return;
	if (skip_walk(path))
		return;
	if (lstat(path, &st) == 0 && S_ISDIR(st.st_mode) &&
	    already_seen(st.st_dev, st.st_ino))
		return;

	dp = opendir(path);
	if (!dp) {
		weprintf("opendir %s:", path);
		return;
	}

	while ((de = readdir(dp))) {
		if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, ".."))
			continue;
		if (!aflag && de->d_name[0] == '.')
			continue;
		if (snprintf(child, sizeof(child), "%s/%s", path, de->d_name) >= (int)sizeof(child)) {
			weprintf("path too long: %s/%s\n", path, de->d_name);
			continue;
		}
		if (lstat(child, &st) < 0) {
			weprintf("lstat %s:", child);
			continue;
		}
		if (dflag && !S_ISDIR(st.st_mode))
			continue;
		ents = ereallocarray(ents, n + 1, sizeof(*ents));
		ents[n].name = estrdup(de->d_name);
		ents[n].dir = S_ISDIR(st.st_mode);
		n++;
	}
	closedir(dp);

	qsort(ents, n, sizeof(*ents), ncmp);

	for (i = 0; i < n; i++) {
		last = (i + 1 == n);
		if (snprintf(child, sizeof(child), "%s/%s", path, ents[i].name) >= (int)sizeof(child)) {
			free(ents[i].name);
			continue;
		}
		printf("%s%s%s\n", prefix, last ? "└── " : "├── ", ents[i].name);
		if (ents[i].dir) {
			ndirs++;
			if (snprintf(nprefix, sizeof(nprefix), "%s%s", prefix,
			             last ? "    " : "│   ") < (int)sizeof(nprefix))
				walk(child, nprefix, depth + 1);
		} else {
			nfiles++;
		}
		free(ents[i].name);
	}
	free(ents);
}

static void
usage(void)
{
	eprintf("usage: %s [-adu] [-L depth] [directory ...]\n", argv0);
}

int
main(int argc, char *argv[])
{
	int i;

	ARGBEGIN {
	case 'a':
		aflag = 1;
		break;
	case 'd':
		dflag = 1;
		break;
	case 'u':
		uflag = 1;
		break;
	case 'L':
		maxdepth = estrtonum(EARGF(usage()), 0, INT_MAX);
		break;
	default:
		usage();
	} ARGEND

	if (!argc) {
		puts(".");
		walk(".", "", 1);
	} else {
		for (i = 0; i < argc; i++) {
			if (i)
				putchar('\n');
			puts(argv[i]);
			walk(argv[i], "", 1);
		}
	}
	printf("\n%d directories, %d files\n", ndirs, nfiles);

	return fshut(stdout, "<stdout>");
}
