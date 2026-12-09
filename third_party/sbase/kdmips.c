/* See LICENSE file for copyright and license details.
 *
 * Dhrystone 2.1 integer benchmark.
 * 1 DMIPS  = 1757 dhrystones/s  (VAX 11/780)
 * 1 kDMIPS = 1000 DMIPS
 */
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "util.h"

#define Ident_1 0
#define Ident_2 1
#define Ident_3 2
#define Ident_4 3
#define Ident_5 4

typedef int Enumeration;
typedef int Boolean;
typedef char Str_30[31];
typedef int Arr_1_Dim[50];
typedef int Arr_2_Dim[50][50];

typedef struct record {
	struct record *Ptr_Comp;
	Enumeration Discr;
	union {
		struct {
			Enumeration Enum_Comp;
			int Int_Comp;
			char Str_Comp[31];
		} var_1;
		struct {
			Enumeration E_Comp_Var;
			char Str_2_Comp[31];
		} var_2;
		struct {
			char Ch_1_Comp;
			char Ch_2_Comp;
		} var_3;
	} variant;
} Rec_Type, *Rec_Pointer;

#define structassign(d, s) memcpy(&(d), &(s), sizeof(d))

static Rec_Pointer Ptr_Glob, Next_Ptr_Glob;
static int Int_Glob;
static Boolean Bool_Glob;
static char Ch_1_Glob, Ch_2_Glob;
static Arr_1_Dim Arr_1_Glob;
static Arr_2_Dim Arr_2_Glob;

static void Proc_1(Rec_Pointer);
static void Proc_2(int *);
static void Proc_3(Rec_Pointer *);
static void Proc_4(void);
static void Proc_5(void);
static void Proc_6(Enumeration, Enumeration *);
static void Proc_7(int, int, int *);
static void Proc_8(Arr_1_Dim, Arr_2_Dim, int, int);
static Enumeration Func_1(char, char);
static Boolean Func_2(Str_30, Str_30);
static Boolean Func_3(Enumeration);

__attribute__((noinline))
static void
Proc_1(Rec_Pointer Ptr_Val_Par)
{
	Rec_Pointer Next_Record = Ptr_Val_Par->Ptr_Comp;

	structassign(*Ptr_Val_Par->Ptr_Comp, *Ptr_Glob);
	Ptr_Val_Par->variant.var_1.Int_Comp = 5;
	Next_Record->variant.var_1.Int_Comp = Ptr_Val_Par->variant.var_1.Int_Comp;
	Next_Record->Ptr_Comp = Ptr_Val_Par->Ptr_Comp;
	Proc_3(&Next_Record->Ptr_Comp);
	if (Next_Record->Discr == Ident_1) {
		Next_Record->variant.var_1.Int_Comp = 6;
		Proc_6(Ptr_Val_Par->variant.var_1.Enum_Comp,
		       &Next_Record->variant.var_1.Enum_Comp);
		Next_Record->Ptr_Comp = Ptr_Glob->Ptr_Comp;
		Proc_7(Next_Record->variant.var_1.Int_Comp, 10,
		       &Next_Record->variant.var_1.Int_Comp);
	} else {
		structassign(*Ptr_Val_Par, *Ptr_Val_Par->Ptr_Comp);
	}
}

__attribute__((noinline))
static void
Proc_2(int *Int_Par_Ref)
{
	int Int_Loc;
	Enumeration Enum_Loc = Ident_2;

	Int_Loc = *Int_Par_Ref + 10;
	do {
		if (Ch_1_Glob == 'A') {
			Int_Loc -= 1;
			*Int_Par_Ref = Int_Loc - Int_Glob;
			Enum_Loc = Ident_1;
		}
	} while (Enum_Loc != Ident_1);
}

__attribute__((noinline))
static void
Proc_3(Rec_Pointer *Ptr_Ref_Par)
{
	if (Ptr_Glob != NULL)
		*Ptr_Ref_Par = Ptr_Glob->Ptr_Comp;
	Proc_7(10, Int_Glob, &Ptr_Glob->variant.var_1.Int_Comp);
}

__attribute__((noinline))
static void
Proc_4(void)
{
	Boolean Bool_Loc;

	Bool_Loc = Ch_1_Glob == 'A';
	Bool_Glob = Bool_Loc | Bool_Glob;
	Ch_2_Glob = 'B';
}

__attribute__((noinline))
static void
Proc_5(void)
{
	Ch_1_Glob = 'A';
	Bool_Glob = 0;
}

__attribute__((noinline))
static void
Proc_6(Enumeration Enum_Val_Par, Enumeration *Enum_Par_Ref)
{
	*Enum_Par_Ref = Enum_Val_Par;
	if (!Func_3(Enum_Val_Par))
		*Enum_Par_Ref = Ident_4;
	switch (Enum_Val_Par) {
	case Ident_1:
		*Enum_Par_Ref = Ident_1;
		break;
	case Ident_2:
		*Enum_Par_Ref = (Int_Glob > 100) ? Ident_1 : Ident_4;
		break;
	case Ident_3:
		*Enum_Par_Ref = Ident_2;
		break;
	case Ident_4:
		break;
	case Ident_5:
		*Enum_Par_Ref = Ident_3;
		break;
	}
}

__attribute__((noinline))
static void
Proc_7(int Int_1_Par_Val, int Int_2_Par_Val, int *Int_Par_Ref)
{
	int Int_Loc;

	Int_Loc = Int_1_Par_Val + 2;
	*Int_Par_Ref = Int_2_Par_Val + Int_Loc;
}

__attribute__((noinline))
static void
Proc_8(Arr_1_Dim Arr_1_Par_Ref, Arr_2_Dim Arr_2_Par_Ref, int Int_1_Par_Val, int Int_2_Par_Val)
{
	int Int_Index, Int_Loc;

	Int_Loc = Int_1_Par_Val + 5;
	Arr_1_Par_Ref[Int_Loc] = Int_2_Par_Val;
	Arr_1_Par_Ref[Int_Loc + 1] = Arr_1_Par_Ref[Int_Loc];
	Arr_1_Par_Ref[Int_Loc + 30] = Int_Loc;
	for (Int_Index = Int_Loc; Int_Index <= Int_Loc + 1; ++Int_Index)
		Arr_2_Par_Ref[Int_Loc][Int_Index] = Int_Loc;
	Arr_2_Par_Ref[Int_Loc][Int_Loc - 1] += 1;
	Arr_2_Par_Ref[Int_Loc + 20][Int_Loc] = Arr_1_Par_Ref[Int_Loc];
	Int_Glob = 5;
}

__attribute__((noinline))
static Enumeration
Func_1(char Ch_1_Par_Val, char Ch_2_Par_Val)
{
	char Ch_1_Loc, Ch_2_Loc;

	Ch_1_Loc = Ch_1_Par_Val;
	Ch_2_Loc = Ch_1_Loc;
	if (Ch_2_Loc != Ch_2_Par_Val)
		return Ident_1;
	Ch_1_Glob = Ch_1_Loc;
	return Ident_2;
}

__attribute__((noinline))
static Boolean
Func_2(Str_30 Str_1_Par_Ref, Str_30 Str_2_Par_Ref)
{
	int Int_Loc;
	char Ch_Loc = 0;

	Int_Loc = 2;
	while (Int_Loc <= 2) {
		if (Func_1(Str_1_Par_Ref[Int_Loc], Str_2_Par_Ref[Int_Loc + 1]) == Ident_1) {
			Ch_Loc = 'A';
			Int_Loc += 1;
		}
	}
	if (Ch_Loc >= 'W' && Ch_Loc < 'Z')
		Int_Loc = 7;
	if (Ch_Loc == 'R')
		return 1;
	if (strcmp(Str_1_Par_Ref, Str_2_Par_Ref) > 0) {
		Int_Loc += 7;
		Int_Glob = Int_Loc;
		return 1;
	}
	return 0;
}

__attribute__((noinline))
static Boolean
Func_3(Enumeration Enum_Par_Val)
{
	Enumeration Enum_Loc;

	Enum_Loc = Enum_Par_Val;
	return Enum_Loc == Ident_3;
}

static void
dhry_once(unsigned long number_of_runs, char *Str_1_Loc)
{
	int Int_1_Loc, Int_2_Loc, Int_3_Loc = 0;
	char Ch_Index;
	Enumeration Enum_Loc;
	Str_30 Str_2_Loc;

	Proc_5();
	Proc_4();
	Int_1_Loc = 2;
	Int_2_Loc = 3;
	strcpy(Str_2_Loc, "DHRYSTONE PROGRAM, 2'ND STRING");
	Enum_Loc = Ident_2;
	Bool_Glob = !Func_2(Str_1_Loc, Str_2_Loc);
	while (Int_1_Loc < Int_2_Loc) {
		Int_3_Loc = 5 * Int_1_Loc - Int_2_Loc;
		Proc_7(Int_1_Loc, Int_2_Loc, &Int_3_Loc);
		Int_1_Loc += 1;
	}
	Proc_8(Arr_1_Glob, Arr_2_Glob, Int_1_Loc, Int_3_Loc);
	Proc_1(Ptr_Glob);
	for (Ch_Index = 'A'; Ch_Index <= Ch_2_Glob; ++Ch_Index) {
		if (Enum_Loc == Func_1(Ch_Index, 'C')) {
			Proc_6(Ident_1, &Enum_Loc);
			strcpy(Str_2_Loc, "DHRYSTONE PROGRAM, 3'RD STRING");
			Int_2_Loc = (int)number_of_runs;
			Int_Glob = (int)number_of_runs;
		}
	}
	Int_2_Loc = Int_2_Loc * Int_1_Loc;
	Int_1_Loc = Int_2_Loc / Int_3_Loc;
	Int_2_Loc = 7 * (Int_2_Loc - Int_3_Loc) - Int_1_Loc;
	Proc_2(&Int_1_Loc);
}

static void
dhry_init(void)
{
	Next_Ptr_Glob = emalloc(sizeof(Rec_Type));
	Ptr_Glob = emalloc(sizeof(Rec_Type));
	Ptr_Glob->Ptr_Comp = Next_Ptr_Glob;
	Ptr_Glob->Discr = Ident_1;
	Ptr_Glob->variant.var_1.Enum_Comp = Ident_3;
	Ptr_Glob->variant.var_1.Int_Comp = 40;
	strcpy(Ptr_Glob->variant.var_1.Str_Comp, "DHRYSTONE PROGRAM, SOME STRING");
	Arr_2_Glob[8][7] = 10;
}

static double
now(void)
{
	struct timespec ts;

	if (clock_gettime(CLOCK_MONOTONIC, &ts) < 0)
		eprintf("clock_gettime:");
	return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static double
dhry_run(unsigned long n)
{
	unsigned long i;
	double t0, t1;
	Str_30 Str_1_Loc;

	strcpy(Str_1_Loc, "DHRYSTONE PROGRAM, 1'ST STRING");
	t0 = now();
	for (i = 1; i <= n; i++)
		dhry_once(n, Str_1_Loc);
	t1 = now();
	return t1 - t0;
}

static void
usage(void)
{
	eprintf("usage: %s [-n loops]\n", argv0);
}

int
main(int argc, char *argv[])
{
	unsigned long n = 0;
	double sec, dps, dmips, kdmips;

	ARGBEGIN {
	case 'n':
		n = estrtonum(EARGF(usage()), 1, LLONG_MAX);
		break;
	default:
		usage();
	} ARGEND

	if (argc)
		usage();

	dhry_init();

	if (!n) {
		n = 10000;
		for (;;) {
			sec = dhry_run(n);
			if (sec >= 0.4)
				break;
			if (n > (ULONG_MAX / 4))
				break;
			n *= 2;
		}
		if (sec > 0)
			n = (unsigned long)((double)n * (2.0 / sec));
		if (n < 1000)
			n = 1000;
	}

	sec = dhry_run(n);
	if (sec <= 0)
		eprintf("run finished in no measurable time, raise -n\n");

	dps = (double)n / sec;
	dmips = dps / 1757.0;
	kdmips = dmips / 1000.0;

	printf("Dhrystone 2.1\n");
	printf("%lu loops in %.3f s\n", n, sec);
	printf("%.0f dhrystones/s\n", dps);
	printf("%.3f DMIPS   (1 DMIPS = 1757 dhrystones/s)\n", dmips);
	printf("%.3f kDMIPS  (1 kDMIPS = 1000 DMIPS)\n", kdmips);

	return fshut(stdout, "<stdout>");
}
