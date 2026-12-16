/* Automatically generated file. Do not edit. 
 * Format:     ANSI C source code
 * Creator:    McStas <http://www.mcstas.org>
 * Instrument: Test_SX.instr (Test_SX)
 * Date:       Wed Dec 16 14:17:23 2026
 * File:       ./Test_SX.c
 * CFLAGS= @NCRYSTALFLAGS@
 */

#ifndef WIN32
#  ifndef OPENACC
#    define _GNU_SOURCE
#  endif
#  define _POSIX_C_SOURCE 200809L
#endif
/* In case of cl.exe on Windows, supppress warnings about #pragma acc */
#ifdef _MSC_EXTENSIONS
#pragma warning(disable: 4068)
#endif

#define MCCODE_STRING " 3.99.99, git"
#define FLAVOR        "mcstas"
#define FLAVOR_UPPER  "MCSTAS"

#define MC_USE_DEFAULT_MAIN
#define MC_TRACE_ENABLED

#include <string.h>
#include <inttypes.h>

typedef double MCNUM;
typedef struct {MCNUM x, y, z;} Coords;
typedef MCNUM Rotation[3][3];
#define MCCODE_BASE_TYPES

/* available random number generators */
#define _RNG_ALG_MT         1
#define _RNG_ALG_KISS       2
/* selection of random number generator */
#ifndef RNG_ALG
#  define RNG_ALG  _RNG_ALG_KISS
#endif
#if RNG_ALG == _RNG_ALG_MT // MT 
#define randstate_t uint32_t
#define RANDSTATE_LEN 1
#elif RNG_ALG == _RNG_ALG_KISS  // KISS
#define randstate_t uint64_t
#define RANDSTATE_LEN 7
#endif

#ifndef MC_NUSERVAR
#define MC_NUSERVAR 10
#endif

/* Particle JUMP control logic */
struct particle_logic_struct {
int dummy;
};

struct _struct_particle {
  double x,y,z; /* position [m] */
  double vx,vy,vz; /* velocity [m/s] */
  double sx,sy,sz; /* spin [0-1] */
  int mcgravitation; /* gravity-state */
  void *mcMagnet;    /* precession-state */
  int allow_backprop; /* allow backprop */
  /* Generic Temporaries: */
  /* May be used internally by components e.g. for special */
  /* return-values from functions used in trace, thusreturned via */
  /* particle struct. (Example: Wolter Conics from McStas, silicon slabs.) */
  double _mctmp_a; /* temp a */
  double _mctmp_b; /* temp b */
  double _mctmp_c; /* temp c */
  randstate_t randstate[RANDSTATE_LEN];
  double t, p;     /* time, event weight */
  long long _uid;  /* Unique event ID */
  long _index;     /* component index where to send this event */
  long _absorbed;  /* flag set to TRUE when this event is to be removed/ignored */
  long _scattered; /* flag set to TRUE when this event has interacted with the last component instance */
  long _restore;   /* set to true if neutron event must be restored */
  long flag_nocoordschange;   /* set to true if particle is jumping */
  struct particle_logic_struct _logic;
  // user variables and comp-injections:
  int  Type;
};
typedef struct _struct_particle _class_particle;

_class_particle _particle_global_randnbuse_var;
_class_particle* _particle = &_particle_global_randnbuse_var;

#pragma acc routine
_class_particle mcgenstate(void);
#pragma acc routine
_class_particle mcsetstate(double x, double y, double z, double vx, double vy, double vz,
			   double t, double sx, double sy, double sz, double p, int mcgravitation, void *mcMagnet, int mcallowbackprop);
#pragma acc routine
_class_particle mcgetstate(_class_particle mcneutron, double *x, double *y, double *z,
                           double *vx, double *vy, double *vz, double *t,
                           double *sx, double *sy, double *sz, double *p);

extern int mcgravitation;      /* flag to enable gravitation */
#pragma acc declare create ( mcgravitation )

_class_particle mcgenstate(void) {
  _class_particle particle = mcsetstate(0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, mcgravitation, NULL, 0);
  return(particle);
}
/*Generated user variable handlers:*/

#pragma acc routine
double particle_getvar(_class_particle *p, char *name, int *suc);

#ifdef OPENACC
#pragma acc routine
int str_comp(char *str1, char *str2);
#endif

double particle_getvar(_class_particle *p, char *name, int *suc){
#ifndef OPENACC
#define str_comp strcmp
#endif
  int s=1;
  double rval=0;
  if(!str_comp("x",name)){rval=p->x;s=0;}
  if(!str_comp("y",name)){rval=p->y;s=0;}
  if(!str_comp("z",name)){rval=p->z;s=0;}
  if(!str_comp("vx",name)){rval=p->vx;s=0;}
  if(!str_comp("vy",name)){rval=p->vy;s=0;}
  if(!str_comp("vz",name)){rval=p->vz;s=0;}
  if(!str_comp("sx",name)){rval=p->sx;s=0;}
  if(!str_comp("sy",name)){rval=p->sy;s=0;}
  if(!str_comp("sz",name)){rval=p->sz;s=0;}
  if(!str_comp("t",name)){rval=p->t;s=0;}
  if(!str_comp("p",name)){rval=p->p;s=0;}
  if(!str_comp("_mctmp_a",name)){rval=p->_mctmp_a;s=0;}
  if(!str_comp("_mctmp_b",name)){rval=p->_mctmp_b;s=0;}
  if(!str_comp("_mctmp_c",name)){rval=p->_mctmp_c;s=0;}
  if(!str_comp("Type",name)){rval=(double)(p->Type);s=0;}
  if (suc!=0x0) {*suc=s;}
  return rval;
}

#pragma acc routine
void* particle_getvar_void(_class_particle *p, char *name, int *suc);

#ifdef OPENACC
#pragma acc routine
int str_comp(char *str1, char *str2);
#endif

void* particle_getvar_void(_class_particle *p, char *name, int *suc){
#ifndef OPENACC
#define str_comp strcmp
#endif
  int s=1;
  void* rval=0;
  if(!str_comp("x",name)) {rval=(void*)&(p->x); s=0;}
  if(!str_comp("y",name)) {rval=(void*)&(p->y); s=0;}
  if(!str_comp("z",name)) {rval=(void*)&(p->z); s=0;}
  if(!str_comp("vx",name)){rval=(void*)&(p->vx);s=0;}
  if(!str_comp("vy",name)){rval=(void*)&(p->vy);s=0;}
  if(!str_comp("vz",name)){rval=(void*)&(p->vz);s=0;}
  if(!str_comp("sx",name)){rval=(void*)&(p->sx);s=0;}
  if(!str_comp("sy",name)){rval=(void*)&(p->sy);s=0;}
  if(!str_comp("sz",name)){rval=(void*)&(p->sz);s=0;}
  if(!str_comp("t",name)) {rval=(void*)&(p->t); s=0;}
  if(!str_comp("p",name)) {rval=(void*)&(p->p); s=0;}
  if(!str_comp("Type",name)){rval=(void*)&(p->Type);s=0;}
  if (suc!=0x0) {*suc=s;}
  return rval;
}

#pragma acc routine
int particle_setvar_void(_class_particle *, char *, void*);

int particle_setvar_void(_class_particle *p, char *name, void* value){
#ifndef OPENACC
#define str_comp strcmp
#endif
  int rval=1;
  if(!str_comp("x",name)) {memcpy(&(p->x),  value, sizeof(double)); rval=0;}
  if(!str_comp("y",name)) {memcpy(&(p->y),  value, sizeof(double)); rval=0;}
  if(!str_comp("z",name)) {memcpy(&(p->z),  value, sizeof(double)); rval=0;}
  if(!str_comp("vx",name)){memcpy(&(p->vx), value, sizeof(double)); rval=0;}
  if(!str_comp("vy",name)){memcpy(&(p->vy), value, sizeof(double)); rval=0;}
  if(!str_comp("vz",name)){memcpy(&(p->vz), value, sizeof(double)); rval=0;}
  if(!str_comp("sx",name)){memcpy(&(p->sx), value, sizeof(double)); rval=0;}
  if(!str_comp("sy",name)){memcpy(&(p->sy), value, sizeof(double)); rval=0;}
  if(!str_comp("sz",name)){memcpy(&(p->sz), value, sizeof(double)); rval=0;}
  if(!str_comp("p",name)) {memcpy(&(p->p),  value, sizeof(double)); rval=0;}
  if(!str_comp("t",name)) {memcpy(&(p->t),  value, sizeof(double)); rval=0;}
  if(!str_comp("Type",name)){memcpy(&(p->Type), value, sizeof(int )); rval=0;}
  return rval;
}

#pragma acc routine
int particle_setvar_void_array(_class_particle *, char *, void*, int);

int particle_setvar_void_array(_class_particle *p, char *name, void* value, int elements){
#ifndef OPENACC
#define str_comp strcmp
#endif
  int rval=1;
  return rval;
}

#pragma acc routine
void particle_restore(_class_particle *p, _class_particle *p0);

void particle_restore(_class_particle *p, _class_particle *p0) {
  p->x  = p0->x;  p->y  = p0->y;  p->z  = p0->z;
  p->vx = p0->vx; p->vy = p0->vy; p->vz = p0->vz;
  p->sx = p0->sx; p->sy = p0->sy; p->sz = p0->sz;
  p->t = p0->t;  p->p  = p0->p;
  p->_absorbed=0; p->_restore=0;
}

#pragma acc routine
double particle_getuservar_byid(_class_particle *p, int id, int *suc){
  int s=1;
  double rval=0;
  switch(id){
  case 0: { rval=(double)(p->Type);s=0;break;}
  }
  if (suc!=0x0) {*suc=s;}
  return rval;
}

#pragma acc routine
void particle_uservar_init(_class_particle *p){
  p->Type=0;
}

#define MC_EMBEDDED_RUNTIME
/* embedding file "mccode-r.h" */

#line 1 "mccode-r.h"
/*******************************************************************************
*
* McCode, neutron/xray ray-tracing package
*         Copyright (C) 1997-2009, All rights reserved
*         Risoe National Laboratory, Roskilde, Denmark
*         Institut Laue Langevin, Grenoble, France
*
* Runtime: share/mccode-r.h
*
* %Identification
* Written by: KN
* Date:    Aug 29, 1997
* Release: mcstas 3.99.99
* Version: $Revision$
*
* Runtime system header for McStas/McXtrace.
*
* In order to use this library as an external library, the following variables
* and macros must be declared (see details in the code)
*
*   struct mcinputtable_struct mcinputtable[];
*   int numipar;
*   metadata_table_t metadata_table[];
*   int num_metadata;
*   char instrument_name[], instrument_source[];
*   int traceenabled, defaultmain;
*   extern MCNUM  mccomp_storein[];
*   extern MCNUM  mcAbsorbProp[];
*   extern MCNUM  mcScattered;
*   #define MCCODE_STRING "the McStas/McXtrace version"
*
* Usage: Automatically embbeded in the c code.
*
* $Id$
*
*******************************************************************************/

#ifndef MCCODE_R_H
#define MCCODE_R_H "$Revision$"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <limits.h>
#include <errno.h>
#include <time.h>
#ifndef _MSC_EXTENSIONS
#include <sys/time.h>
#endif
#include <float.h>
#include <inttypes.h>
#include <stdint.h>
#ifdef OPENACC
#include <openacc.h>
#ifndef GCCOFFLOAD
#include <accelmath.h>
#else
#include <math.h>
#endif
#pragma acc routine
int noprintf();
#pragma acc routine
size_t str_len(const char *s);
#else
#include <math.h>
#endif

/* In case of gcc / clang, ensure to use
   the built-in isnan/isinf functions */
#if defined(__GNUC__) || defined(__clang__)
#  ifdef isnan
#    undef isnan
#  endif
#  ifdef isinf
#    undef isinf
#  endif
#  define isnan(x) __builtin_isnan(x)
#  define isinf(x) __builtin_isinf(x)
#endif

#ifdef _MSC_EXTENSIONS
#ifndef _TIMES_H
#define _TIMES_H

#if defined(WIN32) || defined(_WIN32)
#include <sys/timeb.h>
#include <sys/types.h>
#include <winsock2.h>

int gettimeofday(struct timeval* t,void* timezone);

#define __need_clock_t
#include <time.h>


/* Structure describing CPU time used by a process and its children.  */
struct tms
  {
    clock_t tms_utime;          /* User CPU time.  */
    clock_t tms_stime;          /* System CPU time.  */

    clock_t tms_cutime;         /* User CPU time of dead children.  */
    clock_t tms_cstime;         /* System CPU time of dead children.  */
  };

/* Store the CPU time used by this process and all its
   dead children (and their dead children) in BUFFER.
   Return the elapsed real time, or (clock_t) -1 for errors.
   All times are in CLK_TCKths of a second.  */
clock_t times (struct tms *__buffer);

typedef long long suseconds_t ;



int gettimeofday(struct timeval* t,void* timezone)
{       struct _timeb timebuffer;
        _ftime( &timebuffer );
        t->tv_sec=timebuffer.time;
        t->tv_usec=1000*timebuffer.millitm;
		return 0;
}

clock_t times (struct tms *__buffer) {

	__buffer->tms_utime = clock();
	__buffer->tms_stime = 0;
	__buffer->tms_cstime = 0;
	__buffer->tms_cutime = 0;
	return __buffer->tms_utime;
}


#endif
#endif
#endif

/* If the runtime is embedded in the simulation program, some definitions can
   be made static. */

#ifdef MC_EMBEDDED_RUNTIME
#  define mcstatic
#else
#  define mcstatic
#endif

#ifdef __dest_os
#  if (__dest_os == __mac_os)
#    define MAC
#  endif
#endif

#ifdef __FreeBSD__
#  define NEED_STAT_H
#endif

#if defined(__APPLE__) && defined(__GNUC__)
#  define NEED_STAT_H
#endif

#if defined(WIN32) || defined(_WIN32)
#  define NEED_STAT_H
#  define NEED_TYPES_H
#endif

#ifdef NEED_STAT_H
#  include <sys/stat.h>
#endif

#ifdef NEED_TYPES_H
#  include <sys/types.h>
#endif

#ifndef MC_PATHSEP_C
#if defined(WIN32) || defined(_WIN32)
#    define MC_PATHSEP_C '\\'
#    define MC_PATHSEP_S "\\"
#  else  /* !WIN32 */
#    define MC_PATHSEP_C '/'
#    define MC_PATHSEP_S "/"
#  endif /* !WIN32 */
#endif /* MC_PATHSEP_C */

#if defined(WIN32) || defined(_WIN32)
#if defined _MSC_VER
#include <direct.h>
#elif defined __GNUC__
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#endif
#define mkdir(a,b) mkdir(a)
#define getpid() _getpid()
#endif

/* the version string is replaced when building distribution with mkdist */
#ifndef MCCODE_STRING
#  define MCCODE_STRING " 3.99.99, git"
#endif

#ifndef MCCODE_DATE
#  define MCCODE_DATE "git"
#endif

#ifndef MCCODE_VERSION
#  define MCCODE_VERSION "3.99.99"
#endif

#ifndef __MCCODE_VERSION__
#define __MCCODE_VERSION__ 399099L
#endif

#ifndef MCCODE_NAME
#  define MCCODE_NAME "mcstas"
#endif

#ifndef MCCODE_PARTICLE
#  define MCCODE_PARTICLE "neutron"
#endif

#ifndef MCCODE_PARTICLE_CODE
#  define MCCODE_PARTICLE_CODE 2112
#endif

#ifndef MCCODE_LIBENV
#  define MCCODE_LIBENV "MCSTAS"
#endif

#ifndef FLAVOR_UPPER
#  define FLAVOR_UPPER MCCODE_NAME
#endif

#ifdef MC_PORTABLE
#  ifndef NOSIGNALS
#    define NOSIGNALS 1
#  endif
#endif

#ifdef MAC
#  ifndef NOSIGNALS
#    define NOSIGNALS 1
#  endif
#endif

#if (USE_MPI == 0)
#  undef USE_MPI
#endif

#ifdef USE_MPI  /* default is to disable signals with MPI, as MPICH uses them to communicate */
#  ifndef NOSIGNALS
#    define NOSIGNALS 1
#  endif
#endif

#ifdef OPENACC  /* default is to disable signals with PGI/OpenACC */
#  ifndef NOSIGNALS
#    define NOSIGNALS 1
#  endif
#endif

#ifndef OPENACC
#  ifndef USE_OFF  /* default is to enable OFF when not using PGI/OpenACC */
#    define USE_OFF
#  endif
#  ifndef CPUFUNNEL  /* allow to enable FUNNEL-mode on CPU */
#  ifdef FUNNEL      /* by default disable FUNNEL-mode when not using PGI/OpenACC */
#    undef FUNNEL
#  endif
#  endif
#endif

#if (NOSIGNALS == 0)
#  undef NOSIGNALS
#endif

/** Header information for metadata-r.c ----------------------------------------------------------------------------- */
struct metadata_table_struct { /* stores metadata strings from components */
  char * source;  // component name which provided the metadata
  char * name;    // the name of the metadata
  char * type;    // the MIME type of the metadata (free form, valid identifier)
  char * value;   // the metadata string contents
};
typedef struct metadata_table_struct metadata_table_t;
char * metadata_table_key_component(char* key);
char * metadata_table_key_literal(char * key);
int metadata_table_defined(int, metadata_table_t *, char *);
char * metadata_table_name(int, metadata_table_t *, char *);
char * metadata_table_type(int, metadata_table_t *, char *);
char * metadata_table_literal(int, metadata_table_t *, char *);
void metadata_table_print_all_keys(int no, metadata_table_t * tab);
int metadata_table_print_all_components(int no, metadata_table_t * tab);
int metadata_table_print_component_keys(int no, metadata_table_t * tab, char * key);
/* -------------------------------------------------------------------------- Header information for metadata-r.c --- */

/* Note: the enum instr_formal_types definition MUST be kept
   synchronized with the one in mccode.h and with the
   instr_formal_type_names array in cogen.c. */
enum instr_formal_types
  {
    instr_type_int,
    instr_type_string, instr_type_char,
    instr_type_vector, instr_type_double
  };
struct mcinputtable_struct { /* defines instrument parameters */
  char *name; /* name of parameter */
  void *par;  /* pointer to instrument parameter (variable) */
  enum instr_formal_types type;
  char *val;  /* default value */
  char *unit; /* expected unit for parameter; informational only */
};


#ifndef MCCODE_BASE_TYPES
typedef double MCNUM;
typedef struct {MCNUM x, y, z;} Coords;
typedef MCNUM Rotation[3][3];
#endif

/* the following variables are defined in the McStas generated C code
   but should be defined externally in case of independent library usage */
#ifndef DANSE
extern struct mcinputtable_struct mcinputtable[];         /* list of instrument parameters */
extern int    numipar;                                    /* number of instrument parameters */
extern metadata_table_t metadata_table[];                 /* list of component-defined string metadata */
extern int    num_metadata;                               /* number of component-defined string metadata */
extern char   instrument_name[], instrument_source[]; /* instrument name and filename */
extern char  *instrument_exe;                           /* executable path = argv[0] or NULL */
extern char   instrument_code[];                        /* contains the initial 'instr' file */

#ifndef MC_ANCIENT_COMPATIBILITY
extern int traceenabled, defaultmain;
#endif
#endif


/* Useful macros ============================================================ */


/* SECTION: Dynamic Arrays */
typedef int* IArray1d;
IArray1d create_iarr1d(int n);
void destroy_iarr1d(IArray1d a);

typedef int** IArray2d;
IArray2d create_iarr2d(int nx, int ny);
void destroy_iarr2d(IArray2d a);

typedef int*** IArray3d;
IArray3d create_iarr3d(int nx, int ny, int nz);
void destroy_iarr3d(IArray3d a);

typedef double* DArray1d;
DArray1d create_darr1d(int n);
void destroy_darr1d(DArray1d a);

typedef double** DArray2d;
DArray2d create_darr2d(int nx, int ny);
void destroy_darr2d(DArray2d a);

typedef double*** DArray3d;
DArray3d create_darr3d(int nx, int ny, int nz);
void destroy_darr3d(DArray3d a);


/* MPI stuff */
#ifdef USE_MPI
#include "mpi.h"

#ifdef OMPI_MPI_H  /* openmpi does not use signals: we may install our sighandler */
#ifndef OPENACC    /* ... but only if we are not also running on GPU */
#undef NOSIGNALS
#endif
#endif

/*
 * MPI_MASTER(i):
 * execution of i only on master node
 */
#define MPI_MASTER(statement) { \
  if(mpi_node_rank == mpi_node_root)\
  { statement; } \
}

#ifndef MPI_REDUCE_BLOCKSIZE
#define MPI_REDUCE_BLOCKSIZE 100000
#endif

int mc_MPI_Sum(double* buf, long count);
int mc_MPI_Send(void *sbuf, long count, MPI_Datatype dtype, int dest);
int mc_MPI_Recv(void *rbuf, long count, MPI_Datatype dtype, int source);

/* Evaluate the exit code first: it is often exit(fprintf(stderr, ...)), and
 * the message must be printed before MPI is torn down. MPI_Finalize is
 * collective, so it is only used for a normal (code 0) exit. An error exit
 * from a single rank (e.g. a component INITIALISE failure) must MPI_Abort,
 * otherwise that rank blocks in MPI_Finalize while the others wait for it in
 * MPI_Allreduce - a silent deadlock until the job is killed. */
#define exit(code) do {                                   \
    int mc_exit_code_ = (int)(code);                      \
    if (mc_exit_code_) MPI_Abort(MPI_COMM_WORLD, mc_exit_code_); \
    else MPI_Finalize();                                  \
    exit(mc_exit_code_);                                  \
  } while(0)

#else /* !USE_MPI */
#define MPI_MASTER(instr) instr
#endif /* USE_MPI */


#ifdef USE_MPI
static int mpi_node_count;
#endif

#ifdef USE_THREADS  /* user want threads */
#error Threading (USE_THREADS) support has been removed for very poor efficiency. Use MPI/SSH grid instead.
#endif


void   mcset_ncount(unsigned long long count);    /* wrapper to get mcncount */
#pragma acc routine
unsigned long long int mcget_ncount(void);            /* wrapper to set mcncount */
unsigned long long mcget_run_num(void);           /* wrapper to get mcrun_num=0:mcncount-1 */

/* wall-clock timing for the timing block in mccode.sim (see ADR_20261105_RUNTIME_TIMING) */
long long mccode_time_ns(void);
extern long long mctime_init_ns, mctime_trace_ns, mctime_finally_t0;

/* Following part is only embedded when not redundant with mccode.h ========= */

#ifndef MCCODE_H

#ifndef NOSIGNALS
#include <signal.h>
char  *mcsig_message;
#define SIG_MESSAGE(msg) mcsig_message=(char *)(msg);
#else
#define SIG_MESSAGE(...)
#endif /* !NOSIGNALS */


/* Useful macros and constants ============================================== */


#ifndef FLT_MAX
#define FLT_MAX         3.40282347E+38F /* max decimal value of a "float" */
#endif

#ifndef MIN
#define MIN(a, b)  (((a) < (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)  (((a) > (b)) ? (a) : (b))
#endif
#ifndef SQR
#define SQR(x) ( (x) * (x) )
#endif
#ifndef SIGN
#define SIGN(x) (((x)>0.0)?(1):(-1))
#endif


#  ifndef M_E
#    define M_E        2.71828182845904523536  // e
#  endif
#  ifndef M_LOG2E
#    define M_LOG2E    1.44269504088896340736  //  log2(e)
#  endif
#  ifndef M_LOG10E
#    define M_LOG10E   0.434294481903251827651 //  log10(e)
#  endif
#  ifndef M_LN2
#    define M_LN2      0.693147180559945309417 //  ln(2)
#  endif
#  ifndef M_LN10
#    define M_LN10     2.30258509299404568402  //  ln(10)
#  endif
#  ifndef M_PI
#    define M_PI       3.14159265358979323846  //  pi
#  endif
#  ifndef PI
#    define PI       M_PI                      //  pi - also used in some places
#  endif
#  ifndef M_PI_2
#    define M_PI_2     1.57079632679489661923  //  pi/2
#  endif
#  ifndef M_PI_4
#    define M_PI_4     0.785398163397448309616 //  pi/4
#  endif
#  ifndef M_1_PI
#    define M_1_PI     0.318309886183790671538 //  1/pi
#  endif
#  ifndef M_2_PI
#    define M_2_PI     0.636619772367581343076 //  2/pi
#  endif
#  ifndef M_2_SQRTPI
#    define M_2_SQRTPI 1.12837916709551257390  //  2/sqrt(pi)
#  endif
#  ifndef M_SQRT2
#    define M_SQRT2    1.41421356237309504880  //  sqrt(2)
#  endif
#  ifndef M_SQRT1_2
#    define M_SQRT1_2  0.707106781186547524401 //  1/sqrt(2)
#  endif

#define RAD2MIN  ((180*60)/PI)
#define MIN2RAD  (PI/(180*60))
#define DEG2RAD  (PI/180)
#define RAD2DEG  (180/PI)
#define FWHM2RMS 0.424660900144    /* Convert between full-width-half-max and */
#define RMS2FWHM 2.35482004503     /* root-mean-square (standard deviation) */
#define HBAR     1.05457168e-34    /* [Js] h bar Planck constant CODATA 2002 */
#define MNEUTRON 1.67492728e-27    /* [kg] mass of neutron CODATA 2002 */
#define GRAVITY  9.81              /* [m/s^2] gravitational acceleration */
#define NA       6.02214179e23     /* [#atoms/g .mole] Avogadro's number*/


#define UNSET nan("0x6E6F74736574")
int nans_match(double, double);
int is_unset(double);
int is_valid(double);
int is_set(double);
int all_unset(int n, ...);
int all_set(int n, ...);
int any_unset(int n, ...);
int any_set(int n, ...);


/* wrapper to get absolute and relative position of comp */
/* mccomp_posa and mccomp_posr are defined in McStas generated C code */
#define POS_A_COMP_INDEX(index) (instrument->_position_absolute[index])
#define POS_R_COMP_INDEX(index) (instrument->_position_relative[index])

/* setting parameters based COMP_GETPAR (returned as pointer)         */
/* compname must be given as a string, type and par are symbols.      */
#define COMP_GETPAR3(type, compname, par) \
    &( ((_class_ ## type ##_parameters *) _getvar_parameters(compname))->par )
/* the body of this function depends on component instances, and is cogen'd */
void* _getvar_parameters(char* compname);

int _getcomp_index(char* compname);
long particle_uservar_offset(char *name, char *compname);

/* Uservar access by offset: get it once in INITIALIZE with particle_uservar_offset
   (compname NULL for an instrument USERVAR, else the instance that declares it;
   exits if there is no such uservar), then per ray, also on GPU,
   PARTICLE_USERVAR(_particle, offset, type) is the uservar as an lvalue. */
#define PARTICLE_USERVAR(p, offset, type) (*(type*)((char*)(p) + (offset)))

/* Note: The two-stage approach to COMP_GETPAR is NOT redundant; without it,
* after #define C sample, COMP_GETPAR(C,x) would refer to component C, not to
* component sample. Such are the joys of ANSI C.

* Anyway the usage of COMP_GETPAR requires that we use sometimes bare names...
* NOTE: This can ONLY be used in instrument descriptions, not components.
*/
#define COMP_GETPAR2(comp, par) (_ ## comp ## _var._parameters.par)
#define COMP_GETPAR(comp, par) COMP_GETPAR2(comp,par)

#define INSTRUMENT_GETPAR(par) (_instrument_var._parameters.par)

/* Current component name, index, position and orientation */
/* These macros work because, using class-based functions, "comp" is usually
*  the local variable of the active/current component. */
#define INDEX_CURRENT_COMP (_comp->_index)
#define NAME_CURRENT_COMP (_comp->_name)
#define TYPE_CURRENT_COMP (_comp->_type)
#define POS_A_CURRENT_COMP (_comp->_position_absolute)
#define POS_R_CURRENT_COMP (_comp->_position_relative)
#define ROT_A_CURRENT_COMP (_comp->_rotation_absolute)
#define ROT_R_CURRENT_COMP (_comp->_rotation_relative)

#define NAME_INSTRUMENT (instrument->_name)


/* MCDISPLAY/trace and debugging message sent to stdout */
#ifdef MC_TRACE_ENABLED
#define DEBUG
#endif

#ifdef DEBUG
#define DEBUG_INSTR() if(!mcdotrace); else { printf("INSTRUMENT:\n"); printf("Instrument '%s' (%s)\n", instrument_name, instrument_source); }
#define DEBUG_COMPONENT(name,c,t) if(!mcdotrace); else {\
     printf("COMPONENT: \"%s\"\n"					  \
     "POS: %g, %g, %g, %g, %g, %g, %g, %g, %g, %g, %g, %g\n", \
     name, c.x, c.y, c.z, t[0][0], t[0][1], t[0][2], \
     t[1][0], t[1][1], t[1][2], t[2][0], t[2][1], t[2][2]); \
     fflush(stdout);\
     printf("Component %30s AT (%g,%g,%g)\n", name, c.x, c.y, c.z);\
     fflush(stdout);}
#define DEBUG_INSTR_END() if(!mcdotrace); else printf("INSTRUMENT END:\n");
#define DEBUG_ENTER() if(!mcdotrace); else printf("ENTER:\n");
#define DEBUG_COMP(c) if(!mcdotrace); else printf("COMP: \"%s\"\n", c);
#define DEBUG_LEAVE() if(!mcdotrace); else printf("LEAVE:\n");
#define DEBUG_ABSORB() if(!mcdotrace); else printf("ABSORB:\n");
#else
#define DEBUG_INSTR()
#define DEBUG_COMPONENT(name,c,t)
#define DEBUG_INSTR_END()
#define DEBUG_ENTER()
#define DEBUG_COMP(c)
#define DEBUG_LEAVE()
#define DEBUG_ABSORB()
#endif

// mcDEBUG_STATE and mcDEBUG_SCATTER are defined by mcstas-r.h and mcxtrace-r.h



#ifdef TEST
#define test_printf printf
#else
#define test_printf while(0) printf
#endif

/* send MCDISPLAY message to stdout to show gemoetry */
void mcdis_magnify(char *what);
void mcdis_pencolor(char *hex);
void mcdis_line(double x1, double y1, double z1,
                double x2, double y2, double z2);
void mcdis_dashed_line(double x1, double y1, double z1,
		       double x2, double y2, double z2, int n);
void mcdis_multiline(int count, ...);
void mcdis_rectangle(char* plane, double x, double y, double z,
		     double width, double height);
void mcdis_box(double x, double y, double z,
	       double width, double height, double length, double thickness, double nx, double ny, double nz);
void mcdis_circle(char *plane, double x, double y, double z, double r);
void mcdis_Circle(double x, double y, double z, double r, double nx, double ny, double nz);
void mcdis_cylinder( double x, double y, double z,
		     double r, double height, double thickness, double nx, double ny, double nz);
void mcdis_cone( double x, double y, double z,
        double r, double height, double nx, double ny, double nz);
void mcdis_sphere(double x, double y, double z, double r);


/* random number generation. ================================================ */

#if RNG_ALG == _RNG_ALG_MT  // MT (currently not functional for GPU)
#  define MC_RAND_MAX ((uint32_t)0xffffffffUL)
#  ifndef RANDSTATE_LEN
#    define RANDSTATE_LEN 1
#  endif
#  define srandom(seed) mt_srandom_empty()
#  define random() mt_random()
#  define _random() mt_random()
#elif RNG_ALG == _RNG_ALG_KISS  // KISS
#  ifndef UINT64_MAX
#    define UINT64_MAX ((uint64_t)0xffffffffffffffffULL)
#  endif
#  define MC_RAND_MAX UINT64_MAX
#  ifndef RANDSTATE_LEN
#    define RANDSTATE_LEN 7
#  endif
#  define srandom(seed) kiss_srandom(_particle->randstate, seed)
#  define random() kiss_random(_particle->randstate)
#  define _random() kiss_random(state)
#endif

#pragma acc routine
double _randnorm2(randstate_t* state);

// Component writer interface
#define randnorm() _randnorm2(_particle->randstate)        // NOTE: can't use _randnorm on GPU
#define rand01() _rand01(_particle->randstate)
#define randpm1() _randpm1(_particle->randstate)
#define rand0max(p1) _rand0max(p1, _particle->randstate)
#define randminmax(p1, p2) _randminmax(p1, p2, _particle->randstate)
#define randtriangle() _randtriangle(_particle->randstate)

// Mersenne Twister rng
uint32_t mt_random(void);
void mt_srandom (uint32_t x);
void mt_srandom_empty();

// KISS rng
#pragma acc routine
uint64_t *kiss_srandom(uint64_t state[7], uint64_t seed);
#pragma acc routine
uint64_t kiss_random(uint64_t state[7]);

// Scrambler / hash function
#pragma acc routine seq
randstate_t _hash(randstate_t x);

// internal RNG (transforms) interface
#pragma acc routine
double _rand01(randstate_t* state);
#pragma acc routine
double _randpm1(randstate_t* state);
#pragma acc routine
double _rand0max(double max, randstate_t* state);
#pragma acc routine
double _randminmax(double min, double max, randstate_t* state);
#pragma acc routine
double _randtriangle(randstate_t* state);
// version which pass randstate_t* as opague void*
#pragma acc routine
double _rand01_opague(void* state);

#ifndef DANSE
int init(void);
int raytrace(_class_particle*);
int save(FILE *);
int finally(void);
int display(void);
#endif


/* GPU related algorithms =================================================== */

/*
*  FUNNEL SPLIT, see mccode-r.c.
*/
#ifdef FUNNEL
long funnel_compact(_class_particle* particles, _class_particle* save, long len, long buffer_len);
long funnel_split_expand(_class_particle* particles, _class_particle* save, long L, long first, long N, long buffer_len);
#endif


/* simple vector algebra ==================================================== */


#define vec_prod(x, y, z, x1, y1, z1, x2, y2, z2) \
	vec_prod_func(&x, &y, &z, x1, y1, z1, x2, y2, z2)
#pragma acc routine seq
mcstatic void vec_prod_func(double *x, double *y, double *z,
		double x1, double y1, double z1, double x2, double y2, double z2);

#pragma acc routine seq
mcstatic double scalar_prod(
		double x1, double y1, double z1, double x2, double y2, double z2);

#pragma acc routine seq
mcstatic void norm_func(double *x, double *y, double *z);
#define NORM(x,y,z)	norm_func(&x, &y, &z)

#pragma acc routine seq
void normal_vec(double *nx, double *ny, double *nz,
    double x, double y, double z);

/**
 * Rotate the vector vx,vy,vz psi radians around the vector ax,ay,az
 * and put the result in x,y,z.
 */
#define rotate(x, y, z, vx, vy, vz, phi, ax, ay, az) \
  do { \
    double mcrt_tmpx = (ax), mcrt_tmpy = (ay), mcrt_tmpz = (az); \
    double mcrt_vp, mcrt_vpx, mcrt_vpy, mcrt_vpz; \
    double mcrt_vnx, mcrt_vny, mcrt_vnz, mcrt_vn1x, mcrt_vn1y, mcrt_vn1z; \
    double mcrt_bx, mcrt_by, mcrt_bz; \
    double mcrt_cos, mcrt_sin; \
    NORM(mcrt_tmpx, mcrt_tmpy, mcrt_tmpz); \
    mcrt_vp = scalar_prod((vx), (vy), (vz), mcrt_tmpx, mcrt_tmpy, mcrt_tmpz); \
    mcrt_vpx = mcrt_vp*mcrt_tmpx; \
    mcrt_vpy = mcrt_vp*mcrt_tmpy; \
    mcrt_vpz = mcrt_vp*mcrt_tmpz; \
    mcrt_vnx = (vx) - mcrt_vpx; \
    mcrt_vny = (vy) - mcrt_vpy; \
    mcrt_vnz = (vz) - mcrt_vpz; \
    vec_prod(mcrt_bx, mcrt_by, mcrt_bz, \
             mcrt_tmpx, mcrt_tmpy, mcrt_tmpz, mcrt_vnx, mcrt_vny, mcrt_vnz); \
    mcrt_cos = cos((phi)); mcrt_sin = sin((phi)); \
    mcrt_vn1x = mcrt_vnx*mcrt_cos + mcrt_bx*mcrt_sin; \
    mcrt_vn1y = mcrt_vny*mcrt_cos + mcrt_by*mcrt_sin; \
    mcrt_vn1z = mcrt_vnz*mcrt_cos + mcrt_bz*mcrt_sin; \
    (x) = mcrt_vpx + mcrt_vn1x; \
    (y) = mcrt_vpy + mcrt_vn1y; \
    (z) = mcrt_vpz + mcrt_vn1z; \
  } while(0)

#pragma acc routine
Coords coords_set(MCNUM x, MCNUM y, MCNUM z);
#pragma acc routine
Coords coords_get(Coords a, MCNUM *x, MCNUM *y, MCNUM *z);
#pragma acc routine
Coords coords_add(Coords a, Coords b);
#pragma acc routine
Coords coords_sub(Coords a, Coords b);
#pragma acc routine
Coords coords_neg(Coords a);
#pragma acc routine
Coords coords_scale(Coords b, double scale);
#pragma acc routine
double coords_sp(Coords a, Coords b);
#pragma acc routine
Coords coords_xp(Coords b, Coords c);
#pragma acc routine
double coords_len(Coords a);
#pragma acc routine seq
void   coords_print(Coords a);
#pragma acc routine seq
mcstatic void coords_norm(Coords* c);

#pragma acc routine seq
void rot_set_rotation(Rotation t, double phx, double phy, double phz);
#pragma acc routine seq
int  rot_test_identity(Rotation t);
#pragma acc routine seq
void rot_mul(Rotation t1, Rotation t2, Rotation t3);
#pragma acc routine seq
void rot_copy(Rotation dest, Rotation src);
#pragma acc routine seq
void rot_transpose(Rotation src, Rotation dst);
#pragma acc routine seq
Coords rot_apply(Rotation t, Coords a);

#pragma acc routine seq
void mccoordschange(Coords a, Rotation t, _class_particle *particle);
#pragma acc routine seq
void mccoordschange_polarisation(Rotation t, double *sx, double *sy, double *sz);

double mcestimate_error(double N, double p1, double p2);
void mcreadparams(void);

/* this is now in mcstas-r.h and mcxtrace-r.h as the number of state parameters
is no longer equal */

_class_particle mcgenstate(void);

// trajectory/shape intersection routines
#pragma acc routine seq
int inside_rectangle(double, double, double, double);
#pragma acc routine seq
int box_intersect(double *dt_in, double *dt_out, double x, double y, double z,
      double vx, double vy, double vz, double dx, double dy, double dz);
#pragma acc routine seq
int cylinder_intersect(double *t0, double *t1, double x, double y, double z,
      double vx, double vy, double vz, double r, double h);
#pragma acc routine seq
int sphere_intersect(double *t0, double *t1, double x, double y, double z,
      double vx, double vy, double vz, double r);
// second order equation roots
#pragma acc routine seq
int solve_2nd_order(double *t1, double *t2,
      double A,  double B,  double C);

// random vector generation to shape
// defines silently introducing _particle as the last argument
#define randvec_target_circle(xo, yo, zo, solid_angle, xi, yi, zi, radius) \
  _randvec_target_circle(xo, yo, zo, solid_angle, xi, yi, zi, radius, _particle)
#define randvec_target_rect_angular(xo, yo, zo, solid_angle, xi, yi, zi, height, width, A) \
  _randvec_target_rect_angular(xo, yo, zo, solid_angle, xi, yi, zi, height, width, A, _particle)
#define randvec_target_rect_real(xo, yo, zo, solid_angle, xi, yi, zi, height, width, A, lx, ly, lz, order) \
  _randvec_target_rect_real(xo, yo, zo, solid_angle, xi, yi, zi, height, width, A, lx, ly, lz, order, _particle)
// defines forwarding to "inner" functions
#define randvec_target_sphere randvec_target_circle
#define randvec_target_rect(p0,p1,p2,p3,p4,p5,p6,p7,p8,p9) \
  randvec_target_rect_real(p0,p1,p2,p3,p4,p5,p6,p7,p8,p9,0,0,0,1)
// headers for randvec
#pragma acc routine seq
void _randvec_target_circle(double *xo, double *yo, double *zo,
  double *solid_angle, double xi, double yi, double zi, double radius,
  _class_particle* _particle);
#pragma acc routine seq
void _randvec_target_rect_angular(double *xo, double *yo, double *zo,
  double *solid_angle, double xi, double yi, double zi, double height,
  double width, Rotation A,
  _class_particle* _particle);
#pragma acc routine seq
void _randvec_target_rect_real(double *xo, double *yo, double *zo, double *solid_angle,
  double xi, double yi, double zi, double height, double width, Rotation A,
  double lx, double ly, double lz, int order,
  _class_particle* _particle);


// this is the main()
int mccode_main(int argc, char *argv[]);


#endif /* !MCCODE_H */

#ifndef MCCODE_R_IO_H
#define MCCODE_R_IO_H "$Revision$"

#if (USE_NEXUS == 0)
#undef USE_NEXUS
#endif

#ifndef CHAR_BUF_LENGTH
#define CHAR_BUF_LENGTH 1024
#endif


/* I/O section part ========================================================= */

/* ========================================================================== */

/*                               MCCODE_R_IO_C                                */

/* ========================================================================== */


/* main DETECTOR structure which stores most information to write to data files */
struct mcdetector_struct {
  char   filename[CHAR_BUF_LENGTH];   /* file name of monitor */
  double Position[3];                 /* position of detector component*/
  char   position[CHAR_BUF_LENGTH];   /* position of detector component (string)*/
  Rotation Rotation;                  /* position of detector component*/
  char   options[CHAR_BUF_LENGTH];    /* Monitor_nD style list-mode'options' (string)*/
  char   component[CHAR_BUF_LENGTH];  /* component instance name */
  char   nexuscomp[CHAR_BUF_LENGTH];  /* component naming in NeXus/HDF case */
  char   instrument[CHAR_BUF_LENGTH]; /* instrument name */
  char   type[CHAR_BUF_LENGTH];       /* data type, e.g. 0d, 1d, 2d, 3d */
  char   user[CHAR_BUF_LENGTH];       /* user name, e.g. HOME */
  char   date[CHAR_BUF_LENGTH];       /* date of simulation end/write time */
  char   title[CHAR_BUF_LENGTH];      /* title of detector */
  char   xlabel[CHAR_BUF_LENGTH];     /* X axis label */
  char   ylabel[CHAR_BUF_LENGTH];     /* Y axis label */
  char   zlabel[CHAR_BUF_LENGTH];     /* Z axis label */
  char   xvar[CHAR_BUF_LENGTH];       /* X variable name */
  char   yvar[CHAR_BUF_LENGTH];       /* Y variable name */
  char   zvar[CHAR_BUF_LENGTH];       /* Z variable name */
  char   ncount[CHAR_BUF_LENGTH];     /* number of events initially generated */
  char   limits[CHAR_BUF_LENGTH];     /* X Y Z limits, e.g. [xmin xmax ymin ymax zmin zmax] */
  char   variables[CHAR_BUF_LENGTH];  /* variables written into data block */
  char   statistics[CHAR_BUF_LENGTH]; /* center, mean and half width along axis */
  char   signal[CHAR_BUF_LENGTH];     /* min max and mean of signal (data block) */
  char   values[CHAR_BUF_LENGTH];     /* integrated values e.g. [I I_err N] */
  double xmin,xmax;                   /* min max of axes */
  double ymin,ymax;
  double zmin,zmax;
  double intensity;                   /* integrated values for data block */
  double error;
  double events;
  double min;                         /* statistics for data block */
  double max;
  double mean;
  double centerX;                     /* statistics for axes */
  double halfwidthX;
  double centerY;
  double halfwidthY;
  int    rank;                        /* dimensionaly of monitor, e.g. 0 1 2 3 */
  char   ismean;                      /* data is a mean, not an intensity */
  char   istransposed;                /* flag to transpose matrix for some formats */

  long   m,n,p;                       /* dimensions of data block and along axes */
  long   date_l;                      /* same as date, but in sec since 1970 */

  double *p0, *p1, *p2;               /* pointers to saved data, NULL when freed */
  char   format[CHAR_BUF_LENGTH];    /* format for file generation */
};

typedef struct mcdetector_struct MCDETECTOR;

static   char *dirname             = NULL;      /* name of output directory */
static   char *siminfo_name        = "mccode";  /* default output sim file name */
char    *mcformat                    = NULL;      /* NULL (default) or a specific format */
static   int   mcsave_final        = 0;         /* 1 during the final save, done by all MPI nodes together (see mccode_main) */

/* file I/O definitions and function prototypes */

#ifndef MC_EMBEDDED_RUNTIME /* the mcstatic variables (from mccode-r.c) */
extern FILE * siminfo_file;     /* handle to the output siminfo file */
extern int    mcgravitation;      /* flag to enable gravitation */
extern int    mcdotrace;          /* flag to print MCDISPLAY messages */
#else
mcstatic FILE *siminfo_file        = NULL;
#endif

/* I/O function prototypes ================================================== */

// from msysgit: https://code.google.com/p/msysgit/source/browse/compat/strcasestr.c
char *strcasestr(const char *haystack, const char *needle);

/* output functions */
MCDETECTOR mcdetector_out_0D(char *t, double p0, double p1, double p2, char *c, Coords pos, Rotation rot, int index);
MCDETECTOR mcdetector_out_1D(char *t, char *xl, char *yl,
                  char *xvar, double x1, double x2, long n,
                  double *p0, double *p1, double *p2, char *f, char *c, Coords pos, Rotation rot, int index);
MCDETECTOR mcdetector_out_2D(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2, long m,
                  long n, double *p0, double *p1, double *p2, char *f,
                  char *c, Coords pos, Rotation rot, int index);
/* same, for the weighted mean of a quantity v, from sums over events:
   N, sum(w), sum(w^2), sum(w*v) and sum(w*v^2). The sums are not changed */
MCDETECTOR mcdetector_out_0D_mean(char *t, double p0, double w, double w2, double p1, double p2,
                  char *c, Coords pos, Rotation rot, int index);
MCDETECTOR mcdetector_out_1D_mean(char *t, char *xl, char *yl,
                  char *xvar, double x1, double x2, long n,
                  double *p0, double *w, double *w2, double *p1, double *p2, char *f,
                  char *c, Coords pos, Rotation rot, int index);
MCDETECTOR mcdetector_out_2D_mean(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2, long m, long n,
                  double *p0, double *w, double *w2, double *p1, double *p2, char *f,
                  char *c, Coords pos, Rotation rot, int index);
MCDETECTOR mcdetector_out_list(char *t, char *xl, char *yl,
                  long m, long n, double N,
                  double *p1, char *f,
	          char *c, Coords posa, Rotation rot,char* options, int index);

/* wrappers to output functions, that automatically set NAME and POSITION */
#define DETECTOR_OUT(p0,p1,p2) mcdetector_out_0D(NAME_CURRENT_COMP,p0,p1,p2,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)
#define DETECTOR_OUT_0D(t,p0,p1,p2) mcdetector_out_0D(t,p0,p1,p2,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)
#define DETECTOR_OUT_1D(t,xl,yl,xvar,x1,x2,n,p0,p1,p2,f) \
     mcdetector_out_1D(t,xl,yl,xvar,x1,x2,n,p0,p1,p2,f,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)
#define DETECTOR_OUT_2D(t,xl,yl,x1,x2,y1,y2,m,n,p0,p1,p2,f) \
     mcdetector_out_2D(t,xl,yl,x1,x2,y1,y2,m,n,p0,p1,p2,f,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)
#define DETECTOR_OUT_0D_MEAN(t,p0,w,w2,p1,p2) \
     mcdetector_out_0D_mean(t,p0,w,w2,p1,p2,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)
#define DETECTOR_OUT_1D_MEAN(t,xl,yl,xvar,x1,x2,n,p0,w,w2,p1,p2,f) \
     mcdetector_out_1D_mean(t,xl,yl,xvar,x1,x2,n,p0,w,w2,p1,p2,f,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)
#define DETECTOR_OUT_2D_MEAN(t,xl,yl,x1,x2,y1,y2,m,n,p0,w,w2,p1,p2,f) \
     mcdetector_out_2D_mean(t,xl,yl,x1,x2,y1,y2,m,n,p0,w,w2,p1,p2,f,NAME_CURRENT_COMP,POS_A_CURRENT_COMP,ROT_A_CURRENT_COMP,INDEX_CURRENT_COMP)

#ifdef USE_NEXUS
/* NeXus output: the subset of the frozen NeXus API (napi.h) used by McCode and
   its components, implemented on native HDF5 in mccode-r.c. Names, values and
   the written file layout follow napi5. */
#include <hdf5.h>
typedef void *NXhandle;
typedef int   NXstatus;
typedef int   NXaccess;
typedef char  NXname[128];
typedef struct { char targetPath[1024]; int linkType; } NXlink;
#define NX_OK         1
#define NX_ERROR      0
#define NX_UNLIMITED -1
#define NX_CHAR       4
#define NX_FLOAT64    6
#define NX_INT32     24
#define NXACC_RDWR    2
#define NXACC_CREATE5 5
#define NX_COMP_NONE  100
#define NX_COMP_LZW   200
#define NX_COMP_LZW_LVL0 (100*NX_COMP_LZW + 0)
#define NX_COMP_LZW_LVL1 (100*NX_COMP_LZW + 1)
#define NX_COMP_LZW_LVL2 (100*NX_COMP_LZW + 2)
#define NX_COMP_LZW_LVL3 (100*NX_COMP_LZW + 3)
#define NX_COMP_LZW_LVL4 (100*NX_COMP_LZW + 4)
#define NX_COMP_LZW_LVL5 (100*NX_COMP_LZW + 5)
#define NX_COMP_LZW_LVL6 (100*NX_COMP_LZW + 6)
#define NX_COMP_LZW_LVL7 (100*NX_COMP_LZW + 7)
#define NX_COMP_LZW_LVL8 (100*NX_COMP_LZW + 8)
#define NX_COMP_LZW_LVL9 (100*NX_COMP_LZW + 9)
NXstatus NXopen(const char *filename, NXaccess am, NXhandle *h);
NXstatus NXclose(NXhandle *h);
NXstatus NXmakegroup(NXhandle h, const char *name, const char *nxclass);
NXstatus NXopengroup(NXhandle h, const char *name, const char *nxclass);
NXstatus NXclosegroup(NXhandle h);
NXstatus NXmakedata(NXhandle h, const char *name, int type, int rank, int dims[]);
NXstatus NXcompmakedata(NXhandle h, const char *name, int type, int rank, int dims[], int comp, int chunk[]);
NXstatus NXcompmakedata64(NXhandle h, const char *name, int type, int rank, int64_t dims[], int comp, int64_t chunk[]);
NXstatus NXopendata(NXhandle h, const char *name);
NXstatus NXclosedata(NXhandle h);
NXstatus NXputdata(NXhandle h, const void *data);
NXstatus NXputslab64(NXhandle h, const void *data, const int64_t start[], const int64_t size[]);
NXstatus NXputattr(NXhandle h, const char *name, const void *data, int len, int type);
NXstatus NXgetinfo64(NXhandle h, int *rank, int64_t dims[], int *type);
NXstatus NXgetgroupinfo(NXhandle h, int *n, NXname name, NXname nxclass);
NXstatus NXgetgroupID(NXhandle h, NXlink *link);
NXstatus NXmakelink(NXhandle h, NXlink *link);
void     NXMDisableErrorReporting(void);
void     NXMEnableErrorReporting(void);
extern NXhandle nxhandle;
/* store post-INIT values of component SETTING parameters (called after init()) */
void mccomp_param_runtime_nexus_all(NXhandle f);
#endif

#endif /* ndef MCCODE_R_IO_H */

#endif /* MCCODE_R_H */
#line 1301 "./Test_SX.c"
/* End of file "mccode-r.h". */

/* embedding file "mcstas-r.h" */

#line 1 "mcstas-r.h"
/*******************************************************************************
*
* McStas, neutron ray-tracing package
*         Copyright (C) 1997-2009, All rights reserved
*         Risoe National Laboratory, Roskilde, Denmark
*         Institut Laue Langevin, Grenoble, France
*
* Runtime: share/mcstas-r.h
*
* %Identification
* Written by: KN
* Date:    Aug 29, 1997
* Release: McStas X.Y
* Version: $Revision$
*
* Runtime system header for McStas.
*
* In order to use this library as an external library, the following variables
* and macros must be declared (see details in the code)
*
*   struct mcinputtable_struct mcinputtable[];
*   int mcnumipar;
*   char instrument_name[], instrument_source[];
*   int traceenabled, defaultmain;
*   extern MCNUM  mccomp_storein[];
*   extern MCNUM  instrument.counter_AbsorbProp[];
*   extern MCNUM  mcScattered;
*   #define MCCODE_STRING "the McStas version"
*
* Usage: Automatically embbeded in the c code.
*
* $Id$
*
*******************************************************************************/

#ifndef MCSTAS_R_H
#define MCSTAS_R_H "$Revision$"

/* Following part is only embedded when not redundent with mcstas.h */

#ifndef MCCODE_H

#define AA2MS    629.622368        /* Convert k[1/AA] to v[m/s] */
#define MS2AA    1.58825361e-3     /* Convert v[m/s] to k[1/AA] */
#define K2V      AA2MS
#define V2K      MS2AA
#define Q2V      AA2MS
#define V2Q      MS2AA
#define SE2V     437.393377        /* Convert sqrt(E)[meV] to v[m/s] */
#define VS2E     5.22703725e-6     /* Convert (v[m/s])**2 to E[meV] */

#define SCATTER0 do {DEBUG_SCATTER(); SCATTERED++;} while(0)
#define SCATTER SCATTER0

void SCATTER_func(_class_particle *_particle); /* provides function to SCATTER from within libaries */

#define JUMPTOCOMP(comp) mcneutron->_index = INDEX_COMP(comp);

#define MAGNET_OFF \
  do { \
    mcMagnet = 0; \
  } while(0)

#define ALLOW_BACKPROP \
  do { \
    allow_backprop = 1; \
  } while(0)

#define DISALLOW_BACKPROP \
  do { \
    allow_backprop = 0; \
  } while(0)

#define PROP_MAGNET(dt, ax, ay, az) \
  do { \
  } while (0)

#define mcPROP_DT(dt) \
  do { \
    if (mcMagnet && dt != 0) PROP_MAGNET(dt, 0, 0, 0);\
    x += vx*(dt); \
    y += vy*(dt); \
    z += vz*(dt); \
    t += (dt); \
    if (isnan(p) || isinf(p)) { ABSORB; }\
  } while(0)

/* ADD: E. Farhi, Aug 6th, 2001 PROP_GRAV_DT propagation with acceleration */
#define PROP_GRAV_DT(dt, Ax, Ay, Az) \
  do { \
    if(dt < 0 && allow_backprop == 0) { ABSORB; }\
    if (mcMagnet && dt != 0) PROP_MAGNET(dt, Ax, Ay, Az); \
    x  += vx*(dt) + (Ax)*(dt)*(dt)/2; \
    y  += vy*(dt) + (Ay)*(dt)*(dt)/2; \
    z  += vz*(dt) + (Az)*(dt)*(dt)/2; \
    vx += (Ax)*(dt); \
    vy += (Ay)*(dt); \
    vz += (Az)*(dt); \
    t  += (dt); \
    if (isnan(p) || isinf(p)) { ABSORB; }\
    DISALLOW_BACKPROP;\
  } while(0)


#define PROP_DT(dt) \
  do { \
    if(dt < 0 && allow_backprop == 0) { RESTORE=1; ABSORB; }; \
    if (mcgravitation) { Coords mcLocG; double mc_gx, mc_gy, mc_gz; \
    mcLocG = rot_apply(ROT_A_CURRENT_COMP, coords_set(0,-GRAVITY,0)); \
    coords_get(mcLocG, &mc_gx, &mc_gy, &mc_gz); \
    PROP_GRAV_DT(dt, mc_gx, mc_gy, mc_gz); } \
    else mcPROP_DT(dt); \
    DISALLOW_BACKPROP;\
  } while(0)


/* PROP_X0/Y0/Z0 with gravity absorb a ray that has no root, also one that
   moves within the plane, as mcPROP_X0/Y0/Z0 do for zero normal velocity */
#define PROP_Z0 \
  do { \
    if (mcgravitation) { Coords mcLocG; int mc_ret; \
    double mc_dt, mc_gx, mc_gy, mc_gz; \
    mcLocG = rot_apply(ROT_A_CURRENT_COMP, coords_set(0,-GRAVITY,0)); \
    coords_get(mcLocG, &mc_gx, &mc_gy, &mc_gz); \
    mc_ret = solve_2nd_order(&mc_dt, NULL, -mc_gz/2, -vz, -z); \
    if (mc_ret) {PROP_GRAV_DT(mc_dt, mc_gx, mc_gy, mc_gz); z=0;}\
    else { ABSORB; }; } \
    else mcPROP_Z0; \
    DISALLOW_BACKPROP;\
  } while(0)

#define mcPROP_Z0 \
  do { \
    double mc_dt; \
    if(vz == 0) { ABSORB; }; \
    mc_dt = -z/vz; \
    if(mc_dt < 0 && allow_backprop == 0) { ABSORB; }; \
    mcPROP_DT(mc_dt); \
    z = 0; \
    DISALLOW_BACKPROP;\
  } while(0)

#define PROP_X0 \
  do { \
    if (mcgravitation) { Coords mcLocG; int mc_ret; \
    double mc_dt, mc_gx, mc_gy, mc_gz; \
    mcLocG = rot_apply(ROT_A_CURRENT_COMP, coords_set(0,-GRAVITY,0)); \
    coords_get(mcLocG, &mc_gx, &mc_gy, &mc_gz); \
    mc_ret = solve_2nd_order(&mc_dt, NULL, -mc_gx/2, -vx, -x); \
    if (mc_ret) {PROP_GRAV_DT(mc_dt, mc_gx, mc_gy, mc_gz); x=0;}\
    else { ABSORB; }; } \
    else mcPROP_X0; \
    DISALLOW_BACKPROP;\
  } while(0)

#define mcPROP_X0 \
  do { \
    double mc_dt; \
    if(vx == 0) { ABSORB; }; \
    mc_dt = -x/vx; \
    if(mc_dt < 0 && allow_backprop == 0) { ABSORB; }; \
    mcPROP_DT(mc_dt); \
    x = 0; \
    DISALLOW_BACKPROP;\
  } while(0)

#define PROP_Y0 \
  do { \
    if (mcgravitation) { Coords mcLocG; int mc_ret; \
    double mc_dt, mc_gx, mc_gy, mc_gz; \
    mcLocG = rot_apply(ROT_A_CURRENT_COMP, coords_set(0,-GRAVITY,0)); \
    coords_get(mcLocG, &mc_gx, &mc_gy, &mc_gz); \
    mc_ret = solve_2nd_order(&mc_dt, NULL, -mc_gy/2, -vy, -y); \
    if (mc_ret) {PROP_GRAV_DT(mc_dt, mc_gx, mc_gy, mc_gz); y=0;}\
    else { ABSORB; }; } \
    else mcPROP_Y0; \
    DISALLOW_BACKPROP;\
  } while(0)


#define mcPROP_Y0 \
  do { \
    double mc_dt; \
    if(vy == 0) { ABSORB; }; \
    mc_dt = -y/vy; \
    if(mc_dt < 0 && allow_backprop == 0) { ABSORB; }; \
    mcPROP_DT(mc_dt); \
    y = 0; \
    DISALLOW_BACKPROP; \
  } while(0)


/* Propagation variants that always use straight-line motion. */
#define PROP_NO_G_DT(dt) \
  do { \
    if(dt < 0 && allow_backprop == 0) { RESTORE=1; ABSORB; }; \
    mcPROP_DT(dt); \
    DISALLOW_BACKPROP; \
  } while(0)

#define PROP_NO_G_Z0 \
  do { \
    mcPROP_Z0; \
  } while(0)

#define PROP_NO_G_X0 \
  do { \
    mcPROP_X0; \
  } while(0)

#define PROP_NO_G_Y0 \
  do { \
    mcPROP_Y0; \
  } while(0)


#ifdef DEBUG

#define DEBUG_STATE() if(!mcdotrace); else \
  printf("STATE: %g, %g, %g, %g, %g, %g, %g, %g, %g, %g, %g\n", \
         x,y,z,vx,vy,vz,t,sx,sy,sz,p);
#define DEBUG_SCATTER() if(!mcdotrace); else \
  printf("SCATTER: %g, %g, %g, %g, %g, %g, %g, %g, %g, %g, %g\n", \
         x,y,z,vx,vy,vz,t,sx,sy,sz,p);

#else

#define DEBUG_STATE()
#define DEBUG_SCATTER()

#endif

#endif /* !MCCODE_H */

#endif /* MCSTAS_R_H */
#line 1542 "./Test_SX.c"
/* End of file "mcstas-r.h". */

/* embedding file "mccode-r.c" */

#line 1 "mccode-r.c"
/*******************************************************************************
*
* McCode, neutron/xray ray-tracing package
*         Copyright (C) 1997-2009, All rights reserved
*         Risoe National Laboratory, Roskilde, Denmark
*         Institut Laue Langevin, Grenoble, France
*
* Runtime: share/mccode-r.c
*
* %Identification
* Written by: KN
* Date:    Aug 29, 1997
* Release: McStas X.Y/McXtrace X.Y
* Version: $Revision$
*
* Runtime system for McStas and McXtrace.
* Embedded within instrument in runtime mode.
* Contains SECTIONS:
*   MPI handling (sum, send, recv)
*   format definitions
*   I/O
*   mcdisplay support
*   random numbers
*   coordinates handling
*   vectors math (solve 2nd order, normals, randvec...)
*   parameter handling
*   signal and main handlers
*
* Usage: Automatically embbeded in the c code whenever required.
*
* $Id$
*
*******************************************************************************/

/*******************************************************************************
* The I/O format definitions and functions
*******************************************************************************/


/** Include header files to avoid implicit declarations (not allowed on LLVM) */
#include <ctype.h>
#include <stddef.h> /* offsetof, used by NeXus runtime parameter capture */
#include <sys/types.h>
#ifndef _MSC_EXTENSIONS
#include <dirent.h>
#else
/* McCode includes its own 'dirent' for use with MSVC on Windows */
#include <windirent.h>
#define popen _popen
#define pclose _pclose
#endif
#include <errno.h>
#ifdef __APPLE__
#include <mach/mach_time.h>
#endif

// UNIX specific headers (non-Windows)
#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#include <sys/stat.h>
#endif


#ifndef DANSE
#ifdef MC_ANCIENT_COMPATIBILITY
int traceenabled = 0;
int defaultmain  = 0;
#endif
/* else defined directly in the McCode generated C code */

static   long mcseed                 = 0; /* seed for random generator */
#pragma acc declare create ( mcseed )
static   long mcstartdate            = 0; /* start simulation time */
static   int  mcdisable_output_files = 0; /* --no-output-files */
mcstatic int  mcgravitation          = 0; /* use gravitation flag, for PROP macros */
mcstatic int  mcusedefaults          = 0; /* assume default value for all parameters */
mcstatic int  mcappend               = 0; /* flag to allow append mode on datasets/directories */
mcstatic int  mcdotrace              = 0; /* flag for --trace and messages for DISPLAY */
mcstatic int  mcnexus_embed_idf      = 0; /* flag to embed xml-formatted IDF file for Mantid */
#pragma acc declare create ( mcdotrace )
int      mcallowbackprop             = 0;         /* flag to enable negative/backprop */

/* OpenACC-related segmentation parameters.
   gpu_innerloop is the trip count of one kernel launch: keep it <= INT_MAX,
   larger OpenACC loop counts are not reliable (clamped in mcparseoptions).
   Larger ncount is split into CPU loops around the kernel (raytrace_all). */
int vecsize = 128;
int numgangs = 7813;
unsigned long long gpu_innerloop = 2147483647;

/* Monitor_nD list/buffer-size default */
/* Starting value may be defined using -DND_BUFFER=N */
/* Can further be controlled dynamically using --bufsiz input */
long MONND_BUFSIZ = 10000000;
#ifdef ND_BUFFER
MONND_BUFSIZ = ND_BUFFER;
#endif
 

/* Number of particle histories to simulate. */
#ifdef NEUTRONICS
mcstatic unsigned long long int mcncount             = 1;
mcstatic unsigned long long int mcrun_num            = 0;
#else
#ifdef MCDEFAULT_NCOUNT
mcstatic unsigned long long int mcncount             = MCDEFAULT_NCOUNT;
#else
mcstatic unsigned long long int mcncount             = 1000000;
#endif
#pragma acc declare create ( mcncount )
mcstatic unsigned long long int mcrun_num            = 0;
#pragma acc declare create ( mcrun_num )
#endif /* NEUTRONICS */

#else
#include "mcstas-globals.h"
#endif /* !DANSE */

#ifndef NX_COMPRESSION
#define NX_COMPRESSION NX_COMP_NONE
#endif

#ifndef NOSIGNALS
/* a signal arriving while an event list is written (e.g. a Monitor_nD buffer
   flushed during TRACE) is replayed once the write is done, see
   mcdetector_out_2D_list and sighandler */
static volatile int mcsig_busy    = 0;    /* event list write in progress */
static volatile int mcsig_pending = 0;    /* signal to replay after it */
static volatile int mcsig_replay  = 0;    /* sighandler called for the replay */
static double      *mcsig_skip_p1 = NULL; /* block written just before the replay */
void sighandler(int sig);
#endif

/* String nullification on GPU and other replacements */
#ifdef OPENACC
int noprintf() {
  return 0;
}

int str_comp(char *str1, char *str2) {
  while (*str1 && *str1 == *str2) {
    str1++;
    str2++;
  }
  return (*str1 - *str2);
}

size_t str_len(const char *s)
{
  size_t len = 0;
  if(s != NULL)
  {
    while(*s != '\0')
    {
      ++len;
      ++s;
    }
  }
  return len;
}

#endif

/* SECTION: Predefine (component) parameters ================================= */

int nans_match(double a, double b){
  return (*(uint64_t*)&a == *(uint64_t*)&b);
}
int is_unset(double x){
  return nans_match(x, UNSET);
}
int is_set(double x){
  return !nans_match(x, UNSET);
}
int is_valid(double x){
  return !isnan(x)||is_unset(x);
}
int all_unset(int n, ...){
  va_list ptr;
  va_start(ptr, n);
  int ret=1;
  for (int i=0; i<n; ++i) if(is_set(va_arg(ptr, double))) ret=0;
  va_end(ptr);
  return ret;
}
int all_set(int n, ...){
  va_list ptr;
  va_start(ptr, n);
  int ret=1;
  for (int i=0; i<n; ++i) if(is_unset(va_arg(ptr, double))) ret=0;
  va_end(ptr);
  return ret;
}
int any_unset(int n, ...){
  va_list ptr;
  va_start(ptr, n);
  int ret=0;
  for (int i=0; i<n; ++i) if(is_unset(va_arg(ptr, double))) ret=1;
  va_end(ptr);
  return ret;
}
int any_set(int n, ...){
  va_list ptr;
  va_start(ptr, n);
  int ret=0;
  for (int i=0; i<n; ++i) if(is_set(va_arg(ptr, double))) ret=1;
  va_end(ptr);
  return ret;
}


/* SECTION: Dynamic Arrays ================================================== */
IArray1d create_iarr1d(int n){
  IArray1d arr1d;
  arr1d = calloc(n, sizeof(int));
  if (!arr1d) {
    fprintf(stderr, "Error allocating IArray1d of dimension %i\n",n);
    exit(-1);
  }
  return arr1d;
}

void destroy_iarr1d(IArray1d a){
  free(a);
}

IArray2d create_iarr2d(int nx, int ny){
  IArray2d arr2d;
  arr2d = nx>0 ? calloc(nx, sizeof(int *)) : NULL;
  if (!arr2d) {
    fprintf(stderr, "Error allocating IArray2d of dimension %i x %i\n",nx,ny);
    exit(-1);
  }

  int *p1;
  p1 = calloc(nx*ny, sizeof(int));

  if (!p1) {
    fprintf(stderr, "Error allocating int* array of dimension %i\n",nx*ny);
    exit(-1);
  }
  
  int i;
  for (i=0; i<nx; i++){
    arr2d[i] = &(p1[i*ny]);
  }
  return arr2d;
}

void destroy_iarr2d(IArray2d a){
  free(a[0]);
  free(a);
}

IArray3d create_iarr3d(int nx, int ny, int nz){
  IArray3d arr3d;
  int i, j;

  // 1d
  arr3d = nx>0 && ny>0 ? calloc(nx, sizeof(int **)) : NULL;
  if (!arr3d) {
    fprintf(stderr, "Error allocating IArray3d of dimension %i x %i x %i\n",nx,ny,nz);
    exit(-1);
  }

  // d2
  int **p1;
  p1 = calloc(nx*ny, sizeof(int *));

  if (!p1) {
    fprintf(stderr, "Error allocating int** array of dimension %i\n",nx*ny);
    exit(-1);
  }
  
  for (i=0; i<nx; i++){
    arr3d[i] = &(p1[i*ny]);
  }

  // 3d
  int *p2;
  p2 = calloc(nx*ny*nz, sizeof(int));
  if (!p2) {
    fprintf(stderr, "Error allocating int* array of dimension %i\n",nx*ny*nz);
    exit(-1);
  }
  for (i=0; i<nx; i++){
    for (j=0; j<ny; j++){
      arr3d[i][j] = &(p2[(i*ny+j)*nz]);
    }
  }
  return arr3d;
}

void destroy_iarr3d(IArray3d a){
  free(a[0][0]);
  free(a[0]);
  free(a);
}

DArray1d create_darr1d(int n){
  DArray1d arr1d;
  arr1d = calloc(n, sizeof(double));
  if (!arr1d) {
    fprintf(stderr, "Error allocating DArray1d of dimension %i\n",n);
    exit(-1);
  }
  return arr1d;
}

void destroy_darr1d(DArray1d a){
  free(a);
}

DArray2d create_darr2d(int nx, int ny){
  DArray2d arr2d;
  arr2d = nx>0 ? calloc(nx, sizeof(double *)) : NULL;
  if (!arr2d) {
    fprintf(stderr, "Error allocating DArray2d of dimension %i x %i\n",nx,ny);
    exit(-1);
  }
  double *p1;
  p1 = calloc(nx*ny, sizeof(double));
  if (!p1) {
    fprintf(stderr, "Error allocating double* array of dimension %i\n",nx*ny);
    exit(-1);
  }
  int i;
  for (i=0; i<nx; i++){
    arr2d[i] = &(p1[i*ny]);
  }
  return arr2d;
}

void destroy_darr2d(DArray2d a){
  free(a[0]);
  free(a);
}

DArray3d create_darr3d(int nx, int ny, int nz){
  DArray3d arr3d;

  int i, j;

  // 1d
  arr3d = nx>0 && ny>0 ? calloc(nx, sizeof(double **)) : NULL;
  if (!arr3d) {
    fprintf(stderr, "Error allocating DArray3d of dimension %i x %i x %i\n",nx,ny,nz);
    exit(-1);
  }
  // d2
  double **p1;
  p1 = calloc(nx*ny, sizeof(double *));
  if (!p1) {
    fprintf(stderr, "Error allocating double** array of dimension %i\n",nx*ny);
    exit(-1);
  }
  for (i=0; i<nx; i++){
    arr3d[i] = &(p1[i*ny]);
  }

  // 3d
  double *p2;
  p2 = calloc(nx*ny*nz, sizeof(double));
  if (!p2) {
    fprintf(stderr, "Error allocating double* array of dimension %i\n",nx*ny*nz);
    exit(-1);
  }
  for (i=0; i<nx; i++){
    for (j=0; j<ny; j++){
      arr3d[i][j] = &(p2[(i*ny+j)*nz]);
    }
  }
  return arr3d;
}

void destroy_darr3d(DArray3d a){
  free(a[0][0]);
  free(a[0]);
  free(a);
}


/* SECTION: MPI handling ==================================================== */

#ifdef USE_MPI
/* MPI rank */
static int mpi_node_rank;
static int mpi_node_root = 0;


/*******************************************************************************
* mc_MPI_Reduce: Gathers arrays from MPI nodes using Reduce function.
*******************************************************************************/
int mc_MPI_Sum(double *sbuf, long count)
{
  if (!sbuf || count <= 0) return(MPI_SUCCESS); /* nothing to reduce */
  else {
    /* we must cut the buffer into blocks not exceeding the MPI max buffer size of 32000 */
    long   offset=0;
    double *rbuf=NULL;
    int    length=MPI_REDUCE_BLOCKSIZE; /* defined in mccode-r.h */
    int    i=0;
    rbuf = calloc(count, sizeof(double));
    if (!rbuf)
      exit(-fprintf(stderr, "Error: Out of memory %zi (mc_MPI_Sum)\n", count*sizeof(double)));
    while (offset < count) {
      if (!length || offset+length > count-1) length=count-offset;
      else length=MPI_REDUCE_BLOCKSIZE;
      if (MPI_Allreduce((double*)(sbuf+offset), (double*)(rbuf+offset),
              length, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD) != MPI_SUCCESS)
        return MPI_ERR_COUNT;
      offset += length;
    }

    for (i=0; i<count; i++) sbuf[i] = rbuf[i];
    free(rbuf);
  }
  return MPI_SUCCESS;
} /* mc_MPI_Sum */

/*******************************************************************************
* mc_MPI_Send: Send array to MPI node by blocks to avoid buffer limit
*******************************************************************************/
int mc_MPI_Send(void *sbuf,
                  long count, MPI_Datatype dtype,
                  int dest)
{
  int dsize;
  long offset=0;
  int  tag=1;
  int  length=MPI_REDUCE_BLOCKSIZE; /* defined in mccode-r.h */

  if (!sbuf || count <= 0) return(MPI_SUCCESS); /* nothing to send */
  MPI_Type_size(dtype, &dsize);

  while (offset < count) {
    if (offset+length > count-1) length=count-offset;
    else length=MPI_REDUCE_BLOCKSIZE;
    if (MPI_Send((void*)((char*)sbuf+offset*dsize), length, dtype, dest, tag++, MPI_COMM_WORLD) != MPI_SUCCESS)
      return MPI_ERR_COUNT;
    offset += length;
  }

  return MPI_SUCCESS;
} /* mc_MPI_Send */

/*******************************************************************************
* mc_MPI_Recv: Receives arrays from MPI nodes by blocks to avoid buffer limit
*             the buffer must have been allocated previously.
*******************************************************************************/
int mc_MPI_Recv(void *sbuf,
                  long count, MPI_Datatype dtype,
                  int source)
{
  int dsize;
  long offset=0;
  int  tag=1;
  int  length=MPI_REDUCE_BLOCKSIZE; /* defined in mccode-r.h */

  if (!sbuf || count <= 0) return(MPI_SUCCESS); /* nothing to recv */
  MPI_Type_size(dtype, &dsize);

  while (offset < count) {
    if (offset+length > count-1) length=count-offset;
    else length=MPI_REDUCE_BLOCKSIZE;
    if (MPI_Recv((void*)((char*)sbuf+offset*dsize), length, dtype, source, tag++,
            MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS)
      return MPI_ERR_COUNT;
    offset += length;
  }

  return MPI_SUCCESS;
} /* mc_MPI_Recv */

#endif /* USE_MPI */

/* SECTION: parameters handling ============================================= */

/* Instrument input parameter type handling. */
/*******************************************************************************
* mcparm_double: extract double value from 's' into 'vptr'
*******************************************************************************/
static int
mcparm_double(char *s, void *vptr)
{
  char *p;
  double *v = (double *)vptr;

  if (!s) { *v = 0; return(1); }
  *v = strtod(s, &p);
  if(*s == '\0' || (p != NULL && *p != '\0') || errno == ERANGE)
    return 0;                        /* Failed */
  else
    return 1;                        /* Success */
}

/*******************************************************************************
* mcparminfo_double: display parameter type double
*******************************************************************************/
static char *
mcparminfo_double(char *parmname)
{
  return "double";
}

/*******************************************************************************
* mcparmerror_double: display error message when failed extract double
*******************************************************************************/
static void
mcparmerror_double(char *parm, char *val)
{
  fprintf(stderr, "Error: Invalid value '%s' for floating point parameter %s (mcparmerror_double)\n",
          val, parm);
}

/*******************************************************************************
* mcparmprinter_double: convert double to string
*******************************************************************************/
static void
mcparmprinter_double(char *f, void *vptr)
{
  double *v = (double *)vptr;
  sprintf(f, "%g", *v);
}

/*******************************************************************************
* mcparm_int: extract int value from 's' into 'vptr'
*******************************************************************************/
static int
mcparm_int(char *s, void *vptr)
{
  char *p;
  int *v = (int *)vptr;
  long x;

  if (!s) { *v = 0; return(1); }
  *v = 0;
  x = strtol(s, &p, 10);
  if(x < INT_MIN || x > INT_MAX)
    return 0;                        /* Under/overflow */
  *v = x;
  if(*s == '\0' || (p != NULL && *p != '\0') || errno == ERANGE)
    return 0;                        /* Failed */
  else
    return 1;                        /* Success */
}

/*******************************************************************************
* mcparminfo_int: display parameter type int
*******************************************************************************/
static char *
mcparminfo_int(char *parmname)
{
  return "int";
}

/*******************************************************************************
* mcparmerror_int: display error message when failed extract int
*******************************************************************************/
static void
mcparmerror_int(char *parm, char *val)
{
  fprintf(stderr, "Error: Invalid value '%s' for integer parameter %s (mcparmerror_int)\n",
          val, parm);
}

/*******************************************************************************
* mcparmprinter_int: convert int to string
*******************************************************************************/
static void
mcparmprinter_int(char *f, void *vptr)
{
  int *v = (int *)vptr;
  sprintf(f, "%d", *v);
}

/*******************************************************************************
* mcparm_string: extract char* value from 's' into 'vptr' (copy)
*******************************************************************************/
static int
mcparm_string(char *s, void *vptr)
{
  char **v = (char **)vptr;
  if (!s) { *v = NULL; return(1); }
  *v = (char *)malloc(strlen(s) + 1);
  if(*v == NULL)
  {
    exit(-fprintf(stderr, "Error: Out of memory %li (mcparm_string).\n", (long)strlen(s) + 1));
  }
  strcpy(*v, s);
  return 1;                        /* Success */
}

/*******************************************************************************
* mcparminfo_string: display parameter type string
*******************************************************************************/
static char *
mcparminfo_string(char *parmname)
{
  return "string";
}

/*******************************************************************************
* mcparmerror_string: display error message when failed extract string
*******************************************************************************/
static void
mcparmerror_string(char *parm, char *val)
{
  fprintf(stderr, "Error: Invalid value '%s' for string parameter %s (mcparmerror_string)\n",
          val, parm);
}

/*******************************************************************************
* mcparmprinter_string: convert string to string (including esc chars)
*******************************************************************************/
static void
mcparmprinter_string(char *f, void *vptr)
{
  char **v = (char **)vptr;
  char *p;

  if (!*v) { *f='\0'; return; }
  strcpy(f, "");
  for(p = *v; *p != '\0'; p++)
  {
    switch(*p)
    {
      case '\n':
        strcat(f, "\\n");
        break;
      case '\r':
        strcat(f, "\\r");
        break;
      case '"':
        strcat(f, "\\\"");
        break;
      case '\\':
        strcat(f, "\\\\");
        break;
      default:
        strncat(f, p, 1);
    }
  }
  /* strcat(f, "\""); */
} /* mcparmprinter_string */

/* now we may define the parameter structure, using previous functions */
static struct
  {
    int (*getparm)(char *, void *);
    char * (*parminfo)(char *);
    void (*error)(char *, char *);
    void (*printer)(char *, void *);
} mcinputtypes[] = {
  {
    mcparm_int, mcparminfo_int, mcparmerror_int,
    mcparmprinter_int
  }, {
    mcparm_string, mcparminfo_string, mcparmerror_string,
    mcparmprinter_string
  }, {
    mcparm_string, mcparminfo_string, mcparmerror_string,
    mcparmprinter_string
  }, {
    mcparm_double, mcparminfo_double, mcparmerror_double,
    mcparmprinter_double
  }, {
    mcparm_double, mcparminfo_double, mcparmerror_double,
    mcparmprinter_double
  }
};

/*******************************************************************************
* mcestimate_error: compute sigma from N,p,p2 in Gaussian large numbers approx
*******************************************************************************/
double mcestimate_error(double N, double p1, double p2)
{
  double pmean, n1;
  if(N <= 1)
    return p1;
  pmean = p1 / N;
  n1 = N - 1;
  /* Note: underflow may cause p2 to become zero; the fabs() below guards
     against this. */
  return sqrt((N/n1)*fabs(p2 - pmean*pmean));
}

double (*mcestimate_error_p)
  (double V2, double psum, double p2sum)=mcestimate_error;

/* ========================================================================== */

/*                               MCCODE_R_IO_C                                */

/* ========================================================================== */

#ifndef MCCODE_R_IO_C
#define MCCODE_R_IO_C "$Revision$"

/* SECTION: file i/o handling ================================================ */

#ifndef HAVE_STRCASESTR
// from msysgit: https://code.google.com/p/msysgit/source/browse/compat/strcasestr.c
char *strcasestr(const char *haystack, const char *needle)
{
  int nlen = strlen(needle);
  int hlen = strlen(haystack) - nlen + 1;
  int i;

  for (i = 0; i < hlen; i++) {
    int j;
    for (j = 0; j < nlen; j++) {
            unsigned char c1 = haystack[i+j];
            unsigned char c2 = needle[j];
            if (toupper(c1) != toupper(c2))
                    goto next;
    }
    return (char *) haystack + i;
  next:
    ;
  }
  return NULL;
}


#endif
#ifndef HAVE_STRCASECMP
int strcasecmp( const char *s1, const char *s2 )
{
  int c1, c2;
  do {
    c1 = tolower( (unsigned char) *s1++ );
    c2 = tolower( (unsigned char) *s2++ );
  } while (c1 == c2 && c1 != 0);
  return c2 > c1 ? -1 : c1 > c2;
}
#endif

#ifndef STRACPY
/* this is a replacement to strncpy, but ensures that the copy ends with NULL */
/* http://stracpy.blogspot.fr/2011/04/stracpy-strncpy-replacement.html */
#define STRACPY
char *stracpy(char *destination, const char *source, size_t amount)
{
        if (!destination || !source || !amount) return(NULL);
        while(amount--)
          if((*destination++ = *source++) == '\0') break;
        *destination = '\0';
        return destination;
}
#endif

/*******************************************************************************
* mcfull_file: allocates a full file name=dirname+file. Catenate extension if missing.
*******************************************************************************/
char *mcfull_file(char *name, char *ext)
{
  int   dirlen=0;
  char *mem   =NULL;

  dirlen = dirname ? strlen(dirname) : 0;
  mem = (char*)malloc(dirlen + strlen(name) + CHAR_BUF_LENGTH);
  if(!mem) {
    exit(-fprintf(stderr, "Error: Out of memory %li (mcfull_file)\n", (long)(dirlen + strlen(name) + 256)));
  }
  strcpy(mem, "");

  /* prepend directory name to path if name does not contain a path */
  if (dirlen > 0 && !strchr(name, MC_PATHSEP_C)) {
    strcat(mem, dirname);
    strcat(mem, MC_PATHSEP_S);
  } /* dirlen */

  strcat(mem, name);
  if (!strchr(name, '.') && ext && strlen(ext))
  { /* add extension if not in file name already */
    strcat(mem, ".");
    strcat(mem, ext);
  }
  return(mem);
} /* mcfull_file */

/*******************************************************************************
* mcnew_file: opens a new file within dirname if non NULL
*             the file is opened in "a" (append, create if does not exist)
*             the extension 'ext' is added if the file name does not include one.
*             the last argument is set to 0 if file did not exist, else to 1.
*******************************************************************************/
FILE *mcnew_file(char *name, char *ext, int *exists)
{
  char *mem;
  FILE *file=NULL;

  if (!name || strlen(name) == 0 || mcdisable_output_files) return(NULL);

  mem  = mcfull_file(name, ext); /* create dirname/name.ext */

  /* check for existence */
  file = fopen(mem, "r"); /* for reading -> fails if does not exist */
  if (file) {
    fclose(file);
    *exists=1;
  } else
    *exists=0;

  /* open the file for writing/appending */
#ifdef USE_NEXUS
  if (mcformat && strcasestr(mcformat, "NeXus")) {
    /* NXhandle nxhandle is defined in the .h with USE_NEXUS */
    NXaccess mode = (*exists ? NXACC_RDWR : NXACC_CREATE5);

    if (NXopen(mem, mode, &nxhandle) != NX_OK)
      file = NULL;
    else
      file = (FILE*)&nxhandle; /* to make it non NULL */
  } else
#endif
    file = fopen(mem, "a+");

  if(!file)
    fprintf(stderr, "Warning: could not open output file '%s' for %s (mcnew_file)\n",
      mem, *exists ? "append" : "create");
  free(mem);

  return file;
} /* mcnew_file */

/*******************************************************************************
* mcdetector_statistics: compute detector statistics, error bars, [x I I_err N] 1D
* total:             as for detector_import, replaces the sums over bins
* RETURN:            updated detector structure
* Used by: detector_import
*******************************************************************************/
MCDETECTOR mcdetector_statistics(
  MCDETECTOR detector, const double *total)
{

  if (!detector.p1 || !detector.m)
    return(detector);

  /* compute statistics and update MCDETECTOR structure ===================== */
  double sum_z  = 0, min_z  = 0, max_z  = 0;
  double fmon_x =0,  smon_x = 0, fmon_y =0, smon_y=0, mean_z=0;
  double Nsum=0, P2sum=0;

  double sum_xz = 0, sum_yz = 0, sum_x = 0, sum_y = 0, sum_x2z = 0, sum_y2z = 0;
  int    i,j;
  char   hasnan=0, hasinf=0;
  char   israw = ((char*)strcasestr(detector.format,"raw") != NULL);
  double *this_p1=NULL; /* new 1D McCode array [x I E N]. Freed after writing data */

  /* if McCode/PGPLOT and rank==1 we create a new m*4 data block=[x I E N] */
  if (detector.rank == 1 && strcasestr(detector.format,"McCode")) {
    this_p1 = (double *)calloc(detector.m*detector.n*detector.p*4, sizeof(double));
    if (!this_p1) {
      fprintf(stderr, "Error: Out of memory creating %zi 1D " MCCODE_STRING " data set for file '%s' (detector_import)\n",
        detector.m*detector.n*detector.p*4*sizeof(double*), detector.filename);
      exit(-1);
    }
  }

  max_z = min_z = detector.p1[0];

  /* compute sum and moments (not for lists) */
  if (!strcasestr(detector.format,"list") && detector.m)
  for(j = 0; j < detector.n*detector.p; j++)
  {
    for(i = 0; i < detector.m; i++)
    {
      double x,y,z;
      double N, E;
      long   index= !detector.istransposed ? i*detector.n*detector.p + j : i+j*detector.m;
      char   hasnaninf=0;

      if (detector.m)
        x = detector.xmin + (i + 0.5)/detector.m*(detector.xmax - detector.xmin);
      else x = 0;
      if (detector.n && detector.p)
        y = detector.ymin + (j + 0.5)/detector.n/detector.p*(detector.ymax - detector.ymin);
      else y = 0;
      z = detector.p1[index];
      N = detector.p0 ? detector.p0[index] : 1;
      E = detector.p2 ? detector.p2[index] : 0;
      if (detector.p2 && !israw)
        detector.p2[index] = (*mcestimate_error_p)(N, z, E); /* set sigma */

      if (this_p1) {
        /* fill-in 1D McCode array [x I E N] */
        this_p1[index*4]   = x;
        this_p1[index*4+1] = z;
        this_p1[index*4+2] = detector.p2 ? detector.p2[index] : 0;
        this_p1[index*4+3] = N;
      }

      if (isnan(z) || isnan(E) || isnan(N)) hasnaninf=hasnan=1;
      if (isinf(z) || isinf(E) || isinf(N)) hasnaninf=hasinf=1;

      /* compute stats integrals */
      if (!hasnaninf) {
        sum_xz += x*z;
        sum_yz += y*z;
        sum_x  += x;
        sum_y  += y;
        sum_z  += z;
        sum_x2z += x*x*z;
        sum_y2z += y*y*z;
        if (z > max_z) max_z = z;
        if (z < min_z) min_z = z;

        Nsum += N;
        P2sum += E;
      }

    }
  } /* for j */

  /* compute 1st and 2nd moments. For lists, sum_z=0 so this is skipped. */
  if (sum_z && detector.n*detector.m*detector.p)
  {
    fmon_x = sum_xz/sum_z;
    fmon_y = sum_yz/sum_z;
    smon_x = sum_x2z/sum_z-fmon_x*fmon_x; smon_x = smon_x > 0 ? sqrt(smon_x) : 0;
    smon_y = sum_y2z/sum_z-fmon_y*fmon_y; smon_y = smon_y > 0 ? sqrt(smon_y) : 0;
    mean_z = sum_z/detector.n/detector.m/detector.p;
  }
  if (detector.p0 && strcasestr(detector.format,"list")) { /* p0 is N, see mcdetector_out_list */
    Nsum = *detector.p0;
    detector.p0 = NULL;
  }
  if (total) { Nsum = total[0]; sum_z = total[1]; P2sum = total[2]; }
  /* store statistics into detector */
  detector.intensity = sum_z;
  detector.error     = Nsum ? (*mcestimate_error_p)(Nsum, sum_z, P2sum) : 0;
  detector.events    = Nsum;
  detector.min       = min_z;
  detector.max       = max_z;
  detector.mean      = mean_z;
  detector.centerX   = fmon_x;
  detector.halfwidthX= smon_x;
  detector.centerY   = fmon_y;
  detector.halfwidthY= smon_y;

  /* if McCode/PGPLOT and rank==1 replace p1 with new m*4 1D McCode and clear others */
  if (this_p1) {
    detector.p1 = this_p1;
    detector.n  = detector.m; detector.m  = 4;
    detector.p0 = detector.p2 = NULL;
    detector.istransposed = 1;
  }

  if (detector.n*detector.m*detector.p > 1)
    snprintf(detector.signal, CHAR_BUF_LENGTH,
      "Min=%g; Max=%g; Mean=%g;", detector.min, detector.max, detector.mean);
  else
    strcpy(detector.signal, "None");
  snprintf(detector.values, CHAR_BUF_LENGTH,
    "%g %g %g", detector.intensity, detector.error, detector.events);

  switch (detector.rank) {
    case 1:  snprintf(detector.statistics, CHAR_BUF_LENGTH, "X0=%g; dX=%g;",
      detector.centerX, detector.halfwidthX); break;
    case 2:
    case 3:  snprintf(detector.statistics, CHAR_BUF_LENGTH, "X0=%g; dX=%g; Y0=%g; dY=%g;",
      detector.centerX, detector.halfwidthX, detector.centerY, detector.halfwidthY);
      break;
    default: strcpy(detector.statistics, "None");
  }

  if (hasnan)
    printf("WARNING: Nan detected in component/file %s %s\n",
      detector.component, strlen(detector.filename) ? detector.filename : "");
  if (hasinf)
    printf("WARNING: Inf detected in component/file %s %s\n",
      detector.component, strlen(detector.filename) ? detector.filename : "");

  return(detector);

} /* mcdetector_statistics */

/*******************************************************************************
* detector_import: build detector structure, merge non-lists from MPI
*                    compute basic stat, write "Detector:" line
* total:             NULL for an intensity, else see mcdetector_write_1D
* RETURN:            detector structure. Invalid data if detector.p1 == NULL
*                    Invalid detector sets m=0 and filename=""
*                    Simulation data  sets m=0 and filename=siminfo_name
* This function is equivalent to the old 'mcdetector_out', returning a structure
*******************************************************************************/
MCDETECTOR detector_import(
  char *format,
  char *component, char *title,
  long m, long n,  long p,
  char *xlabel, char *ylabel, char *zlabel,
  char *xvar, char *yvar, char *zvar,
  double x1, double x2, double y1, double y2, double z1, double z2,
  char *filename,
  double *p0, double *p1, double *p2,
  Coords position, Rotation rotation, int index,
  const double *total)
{
  time_t t;       /* for detector.date */
  long   date_l;  /* date as a long number */
  char   istransposed=0;
  char   c[CHAR_BUF_LENGTH]; /* temp var for signal label */

  MCDETECTOR detector;
  detector.options[0] = '\0'; /* only the 2D/list paths set it; the NeXus writer reads it for all */

  /* build MCDETECTOR structure ============================================= */
  /* make sure we do not have NULL for char fields */

  /* these also apply to simfile */
  strncpy (detector.filename,  filename ? filename : "",        CHAR_BUF_LENGTH);
  strncpy (detector.format,    format   ? format   : "McCode" , CHAR_BUF_LENGTH);
  /* add extension if missing */
  if (strlen(detector.filename) && !strchr(detector.filename, '.'))
  { /* add extension if not in file name already */
    strcat(detector.filename, ".dat");
  }
  strncpy (detector.component, component ? component : MCCODE_STRING " component", CHAR_BUF_LENGTH);
  #ifdef USE_NEXUS
  char pref[5];
  if (index-1 < 10) {
    sprintf(pref,"000");
  } else if (index-1 < 100) {
    sprintf(pref,"00");
  } else if (index-1 < 1000) {
    sprintf(pref,"0");
  } else if (index-1 < 10000) {
    sprintf(pref,"");
  } else {
    fprintf(stderr,"Error, no support for > 10000 comps at the moment!\n");
    exit(-1);
  }
  sprintf(detector.nexuscomp,"%s%d_%s",pref,index-1,detector.component);
  #endif

  snprintf(detector.instrument, CHAR_BUF_LENGTH, "%s (%s)", instrument_name, instrument_source);
  snprintf(detector.user, CHAR_BUF_LENGTH,      "%s on %s",
        getenv("USER") ? getenv("USER") : MCCODE_NAME,
        getenv("HOST") ? getenv("HOST") : "localhost");
  time(&t);         /* get current write time */
  date_l = (long)t; /* same but as a long */
  snprintf(detector.date, CHAR_BUF_LENGTH, "%s", ctime(&t));
  if (strlen(detector.date))   detector.date[strlen(detector.date)-1] = '\0'; /* remove last \n in date */
  detector.date_l = date_l;

  if (!mcget_run_num() || mcget_run_num() >= mcget_ncount())
    snprintf(detector.ncount, CHAR_BUF_LENGTH, "%llu", mcget_ncount()
#ifdef USE_MPI
*mpi_node_count
#endif
  );
  else
    snprintf(detector.ncount, CHAR_BUF_LENGTH, "%g/%g", (double)mcget_run_num(), (double)mcget_ncount());

  detector.ismean     = total != NULL;
  detector.p0         = p0;
  detector.p1         = p1;
  detector.p2         = p2;

  /* handle transposition (not for NeXus) */
  if (!strcasestr(detector.format, "NeXus")) {
    if (m<0 || n<0 || p<0)             istransposed = !istransposed;
    if (strcasestr(detector.format, "transpose")) istransposed = !istransposed;
    if (istransposed) { /* do the swap once for all */
      long i=m; m=n; n=i;
    }
  }

  m=labs(m); n=labs(n); p=labs(p); /* make sure dimensions are positive */
  detector.istransposed = istransposed;

  /* determine detector rank (dimensionality) */
  if (!m || !n || !p || !p1) detector.rank = 4; /* invalid: exit with m=0 filename="" */
  else if (m*n*p == 1)       detector.rank = 0; /* 0D */
  else if ((n == 1 || m == 1)
        && !strcasestr(detector.format, "list")) detector.rank = 1; /* 1D (a single-event list stays a list) */
  else if (p == 1)           detector.rank = 2; /* 2D */
  else                       detector.rank = 3; /* 3D */

  /* from rank, set type */
  switch (detector.rank) {
    case 0:  strcpy(detector.type,  "array_0d"); m=n=p=1; break;
    case 1:  snprintf(detector.type, CHAR_BUF_LENGTH, "array_1d(%ld)", m*n*p); m *= n*p; n=p=1; break;
    case 2:  if(!strcasestr(detector.format,"list")) {
               snprintf(detector.type, CHAR_BUF_LENGTH, "array_2d(%ld, %ld)", m, n*p); n *= p; p=1;
             } else {
               snprintf(detector.type, CHAR_BUF_LENGTH, "list(%ld, %ld)", m, n*p); n *= p; p=1;
             } break;
    case 3:  snprintf(detector.type, CHAR_BUF_LENGTH, "array_3d(%ld, %ld, %ld)", m, n, p); break;
    default: m=0; strcpy(detector.type, ""); strcpy(detector.filename, "");/* invalid */
  }

  detector.m    = m;
  detector.n    = n;
  detector.p    = p;

  /* these only apply to detector files ===================================== */

  detector.Position[0]=position.x;
  detector.Position[1]=position.y;
  detector.Position[2]=position.z;
  rot_copy(detector.Rotation,rotation);
  snprintf(detector.position, CHAR_BUF_LENGTH, "%g %g %g", position.x, position.y, position.z);
  /* may also store actual detector orientation in the future */

  snprintf(detector.title, CHAR_BUF_LENGTH, "%s", title && strlen(title) ? title : component);
  snprintf(detector.xlabel, CHAR_BUF_LENGTH, "%s", xlabel && strlen(xlabel) ? xlabel : "X"); /* axis labels */
  snprintf(detector.ylabel, CHAR_BUF_LENGTH, "%s", ylabel && strlen(ylabel) ? ylabel : "Y");
  snprintf(detector.zlabel, CHAR_BUF_LENGTH, "%s", zlabel && strlen(zlabel) ? zlabel : "Z");
  snprintf(detector.xvar, CHAR_BUF_LENGTH, "%s", xvar && strlen(xvar) ? xvar :       "x"); /* axis variables */
  snprintf(detector.yvar, CHAR_BUF_LENGTH, "%s", yvar && strlen(yvar) ? yvar :       detector.xvar);
  snprintf(detector.zvar, CHAR_BUF_LENGTH, "%s", zvar && strlen(zvar) ? zvar :       detector.yvar);

  /* set "variables" as e.g. "I I_err N" */
  strcpy(c, "I ");
  if (strlen(detector.zvar))      snprintf(c, 33, "%s", detector.zvar);
  else if (strlen(detector.yvar)) snprintf(c, 33, "%s", detector.yvar);
  else if (strlen(detector.xvar)) snprintf(c, 33, "%s", detector.xvar);

  if (detector.rank == 1)
    snprintf(detector.variables, CHAR_BUF_LENGTH, "%s %s %s_err N", detector.xvar, c, c);
  else
    snprintf(detector.variables, CHAR_BUF_LENGTH, "%s %s_err N", c, c);

  /* limits */
  detector.xmin = x1;
  detector.xmax = x2;
  detector.ymin = y1;
  detector.ymax = y2;
  detector.zmin = z1;
  detector.zmax = z2;
  if (abs(detector.rank) == 1)
    snprintf(detector.limits, CHAR_BUF_LENGTH, "%g %g", x1, x2);
  else if (detector.rank == 2)
    snprintf(detector.limits, CHAR_BUF_LENGTH, "%g %g %g %g", x1, x2, y1, y2);
  else
    snprintf(detector.limits, CHAR_BUF_LENGTH, "%g %g %g %g %g %g", x1, x2, y1, y2, z1, z2);

  /* if MPI and nodes_nb > 1: reduce data sets when using MPI =============== */
#ifdef USE_MPI
  if (!strcasestr(detector.format,"list") && mpi_node_count > 1 && m) {
    /* we save additive data: reduce everything into mpi_node_root */
    if (p0) mc_MPI_Sum(p0, m*n*p);
    if (p1) mc_MPI_Sum(p1, m*n*p);
    if (p2) mc_MPI_Sum(p2, m*n*p);
    if (!p0) {  /* additive signal must be then divided by the number of nodes */
      int i;
      for (i=0; i<m*n*p; i++) {
        p1[i] /= mpi_node_count;
        if (p2) p2[i] /= mpi_node_count;
      }
    }
  }
#endif /* USE_MPI */

  /* compute statistics, Nsum, intensity, Error bars */
  detector = mcdetector_statistics(detector, total);

#ifdef USE_MPI
  /* slaves are done */
  if(mpi_node_rank != mpi_node_root) {
    return detector;
  }
#endif

  /* output "Detector:" line ================================================ */
  /* when this is a detector written by a component (not the SAVE from instrument),
     not an event lists */
  if (!m) return(detector);
  if (!strcasestr(detector.format,"list")) {
    if (!strcmp(detector.component, instrument_name)) {
      if (strlen(detector.filename))  /* we name it from its filename, or from its title */
        snprintf(c, CHAR_BUF_LENGTH, "%s", detector.filename);
      else
        snprintf(c, CHAR_BUF_LENGTH, "%s", instrument_name);
    } else
      snprintf(c, CHAR_BUF_LENGTH, "%s", detector.component);  /* usual detectors written by components */

    printf("Detector: %s_I=%g %s_ERR=%g %s_N=%g",
           c, detector.intensity,
           c, detector.error,
           c, detector.events);
    printf(" \"%s\"\n", strlen(detector.filename) ? detector.filename : detector.component);
  }


  return(detector);
} /* detector_import */

/* end MCDETECTOR import section ============================================ */

















/* ========================================================================== */

/*                               ASCII output                                 */
/*     The SIM file is YAML based, the data files have '#' headers            */

/* ========================================================================== */


/*******************************************************************************
* mcinfo_out: output instrument tags/info (only in SIM)
* Used in: siminfo_init (ascii), mcinfo(stdout)
*******************************************************************************/
static void mcinfo_out(char *pre, FILE *f)
{
  char Parameters[CHAR_BUF_LENGTH] = "";
  int  i;

  if (!f || mcdisable_output_files) return;

  /* create parameter string ================================================ */
  for(i = 0; i < numipar; i++)
  {
    char ThisParam[CHAR_BUF_LENGTH];
    if (strlen(mcinputtable[i].name) > CHAR_BUF_LENGTH) break;
    snprintf(ThisParam, CHAR_BUF_LENGTH, " %s(%s)", mcinputtable[i].name,
            (*mcinputtypes[mcinputtable[i].type].parminfo)
                (mcinputtable[i].name));
    if (strlen(Parameters) + strlen(ThisParam) + 1 >= CHAR_BUF_LENGTH) break;
    strcat(Parameters, ThisParam);
  }

  /* output data ============================================================ */
  if (f != stdout)
    fprintf(f, "%sFile: %s%c%s\n",    pre, dirname, MC_PATHSEP_C, siminfo_name);
  else
    fprintf(f, "%sCreator: %s\n",     pre, MCCODE_STRING);

  fprintf(f, "%sSource: %s\n",   pre, instrument_source);
  fprintf(f, "%sParameters: %s\n",    pre, Parameters);

  fprintf(f, "%sTrace_enabled: %s\n", pre, traceenabled ? "yes" : "no");
  fprintf(f, "%sDefault_main: %s\n",  pre, defaultmain ?  "yes" : "no");
#ifdef MC_EMBEDDED_RUNTIME
  fprintf(f, "%sEmbedded_runtime: %s\n", pre, "yes");
#else
  fprintf(f, "%sEmbedded_runtime: %s\n", pre, "no");
#endif
#ifdef USE_MPI
  fprintf(f, "%sMPI_enabled: %s\n", pre, "yes");
#else
  fprintf(f, "%sMPI_enabled: %s\n", pre, "no");
#endif
#ifdef OPENACC
  fprintf(f, "%sOpenACC_enabled: %s\n", pre, "yes");
#else
  fprintf(f, "%sOpenACC_enabled: %s\n", pre, "no");
#endif
#ifdef USE_NEXUS
  fprintf(f, "%sNeXus_enabled: %s\n", pre, "yes");
#else
  fprintf(f, "%sNeXus_enabled: %s\n", pre, "no");
#endif

  fflush(f);
} /* mcinfo_out */

/*******************************************************************************
* mcruninfo_out: output simulation tags/info (both in SIM and data files)
* Used in: siminfo_init (ascii case), mcdetector_out_xD_ascii
*******************************************************************************/
static void mcruninfo_out(char *pre, FILE *f)
{
  int i;
  char Parameters[CHAR_BUF_LENGTH];

  if (!f || mcdisable_output_files) return;

  fprintf(f, "%sFormat: %s%s\n",      pre,
    mcformat && strlen(mcformat) ? mcformat : MCCODE_NAME,
    mcformat && strcasestr(mcformat,"McCode") ? " with text headers" : "");
  fprintf(f, "%sURL: %s\n",         pre, "http://www.mccode.org");
  fprintf(f, "%sCreator: %s\n",     pre, MCCODE_STRING);
  fprintf(f, "%sInstrument: %s\n", pre, instrument_source);
  fprintf(f, "%sNcount: %llu\n",        pre, mcget_ncount());
  fprintf(f, "%sTrace: %s\n",       pre, mcdotrace ? "yes" : "no");
  fprintf(f, "%sGravitation: %s\n", pre, mcgravitation ? "yes" : "no");
  snprintf(Parameters, CHAR_BUF_LENGTH, "%ld", mcseed);
  fprintf(f, "%sSeed: %s\n",        pre, Parameters);
  fprintf(f, "%sDirectory: %s\n",        pre, dirname ? dirname : ".");
#ifdef USE_MPI
  if (mpi_node_count > 1)
    fprintf(f, "%sNodes: %i\n",        pre, mpi_node_count);
#endif

  // TODO Consider replacing this by a a call to `mcparameterinfo_out(pre+"Param: ", f)`
  /* output parameter string ================================================ */
  for(i = 0; i < numipar; i++) {
      if (mcinputtable[i].par){
	/* Parameters with a default value */
	if(mcinputtable[i].val && strlen(mcinputtable[i].val)){
	  (*mcinputtypes[mcinputtable[i].type].printer)(Parameters, mcinputtable[i].par);
	  fprintf(f, "%sParam: %s=%s\n", pre, mcinputtable[i].name, Parameters);
        /* ... and those without */
	}else{
	  fprintf(f, "%sParam: %s=NULL\n", pre, mcinputtable[i].name);
	}
      }
  }
  fflush(f);
} /* mcruninfo_out */

/*******************************************************************************
 * @brief Print parameter information to the specified file
 * @param pre any beginning-of-line padding
 * @param f the output file
 */
static void mcparameterinfo_out(char * pre, FILE *f){
  if (!f || mcdisable_output_files) return;

  unsigned int nchar = 4;
  for (int i=0; i < numipar; ++i){
    if (mcinputtable[i].par && mcinputtable[i].val && strlen(mcinputtable[i].val) > nchar)
      nchar = strlen(mcinputtable[i].val);
  }
  char * buffer = calloc(nchar+1, sizeof(char));

  if (!buffer) {
    exit(1);
  }

  for (int i=0; i < numipar; ++i) {
    if (mcinputtable[i].par) {
      char * name = mcinputtable[i].name;
      if (mcinputtable[i].val && strlen(mcinputtable[i].val)) {
        mcinputtypes[mcinputtable[i].type].printer(buffer, mcinputtable[i].par);
      } else {
        strcpy(buffer, "NULL");
      }
      if (strlen(mcinputtable[i].unit)){
        //fprintf(f, "%s%s %s (\"%s\") = %s\n", pre, mcinputtypes[mcinputtable[i].type].parminfo(name), name, mcinputtable[i].unit, buffer);
        fprintf(f, "%s%s %s/\"%s\" = %s\n", pre, mcinputtypes[mcinputtable[i].type].parminfo(name), name, mcinputtable[i].unit, buffer);
      } else {
        fprintf(f, "%s%s %s = %s\n", pre, mcinputtypes[mcinputtable[i].type].parminfo(name), name, buffer);
      }
    }
  }

  free(buffer);
}

/*******************************************************************************
* siminfo_out:    wrapper to fprintf(siminfo_file)
*******************************************************************************/
void siminfo_out(char *format, ...)
{
  va_list ap;

#ifdef USE_NEXUS
  if (siminfo_file == (FILE*)&nxhandle) return; /* NeXus: not a FILE */
#endif
  if(siminfo_file && !mcdisable_output_files)
  {
    va_start(ap, format);
    vfprintf(siminfo_file, format, ap);
    va_end(ap);
  }
} /* siminfo_out */


/*******************************************************************************
* mcdatainfo_out: output detector header
*   mcdatainfo_out(prefix, file_handle, detector) writes info to data file
*******************************************************************************/
static void
mcdatainfo_out(char *pre, FILE *f, MCDETECTOR detector)
{
  if (!f || !detector.m || mcdisable_output_files) return;

  /* output data ============================================================ */
  fprintf(f, "%sDate: %s (%li)\n",       pre, detector.date, detector.date_l);
  fprintf(f, "%stype: %s\n",       pre, detector.type);
  fprintf(f, "%sSource: %s\n",     pre, detector.instrument);
  fprintf(f, "%scomponent: %s\n",  pre, detector.component);
  fprintf(f, "%sposition: %s\n",   pre, detector.position);

  fprintf(f, "%stitle: %s\n",      pre, detector.title);
  fprintf(f, !mcget_run_num() || mcget_run_num() >= mcget_ncount() ?
             "%sNcount: %s\n" :
             "%sratio: %s\n",  pre, detector.ncount);
  fprintf(f, "%smean: %s\n", pre, detector.ismean ? "yes" : "no");

  if (strlen(detector.filename)) {
    fprintf(f, "%sfilename: %s\n", pre, detector.filename);
  }

  fprintf(f, "%sstatistics: %s\n", pre, detector.statistics);
  fprintf(f, "%ssignal: %s\n",     pre, detector.signal);
  fprintf(f, "%svalues: %s\n",     pre, detector.values);

  if (detector.rank >= 1)
  {
    fprintf(f, "%sxvar: %s\n",     pre, detector.xvar);
    fprintf(f, "%syvar: %s\n",     pre, detector.yvar);
    fprintf(f, "%sxlabel: %s\n",   pre, detector.xlabel);
    fprintf(f, "%sylabel: %s\n",   pre, detector.ylabel);
    if (detector.rank > 1) {
      fprintf(f, "%szvar: %s\n",   pre, detector.zvar);
      fprintf(f, "%szlabel: %s\n", pre, detector.zlabel);
    }
  }

  fprintf(f,
    abs(detector.rank)==1 ?
             "%sxlimits: %s\n" :
             "%sxylimits: %s\n", pre, detector.limits);
  fprintf(f, "%svariables: %s\n", pre,
    strcasestr(detector.format, "list") ? detector.ylabel : detector.variables);

  fflush(f);

} /* mcdatainfo_out */

/* mcdetector_out_array_ascii: output a single array to a file
 *   m: columns
 *   n: rows
 *   p: array
 *   f: file handle (already opened)
 */
static void mcdetector_out_array_ascii(long m, long n, double *p, FILE *f, char istransposed)
{
  if(f)
  {
    int i,j;
    for(j = 0; j < n; j++)
    {
      for(i = 0; i < m; i++)
      {
          fprintf(f, "%.10g ", p[!istransposed ? i*n + j : j*m+i]);
      }
      fprintf(f,"\n");
    }
  }
} /* mcdetector_out_array_ascii */

/*******************************************************************************
* mcdetector_out_0D_ascii: called by mcdetector_out_0D for ascii output
*******************************************************************************/
MCDETECTOR mcdetector_out_0D_ascii(MCDETECTOR detector)
{
  int exists=0;
  FILE *outfile = NULL;

  /* Write data set information to simulation description file. */
  MPI_MASTER(
    siminfo_out("\nbegin data\n"); // detector.component
    mcdatainfo_out("  ", siminfo_file, detector);
    siminfo_out("end data\n");
    /* Don't write if filename is NULL: mcnew_file handles this (return NULL) */
    outfile = mcnew_file(detector.component, "dat", &exists);
    if(outfile)
    {
      /* write data file header and entry in simulation description file */
      mcruninfo_out( "# ", outfile);
      mcdatainfo_out("# ", outfile, detector);
      /* write I I_err N */
      fprintf(outfile, "%g %g %g\n",
        detector.intensity, detector.error, detector.events);
      fclose(outfile);
    }
  ); /* MPI_MASTER */
  return(detector);
} /* mcdetector_out_0D_ascii */

/*******************************************************************************
* mcdetector_out_1D_ascii: called by mcdetector_out_1D for ascii output
*******************************************************************************/
MCDETECTOR mcdetector_out_1D_ascii(MCDETECTOR detector)
{
  int exists=0;
  FILE *outfile = NULL;

  MPI_MASTER(
    /* Write data set information to simulation description file. */
    siminfo_out("\nbegin data\n"); // detector.filename
    mcdatainfo_out("  ", siminfo_file, detector);
    siminfo_out("end data\n");
    /* Loop over array elements, writing to file. */
    /* Don't write if filename is NULL: mcnew_file handles this (return NULL) */
    outfile = mcnew_file(detector.filename, "dat", &exists);
    if(outfile)
    {
      /* write data file header and entry in simulation description file */
      mcruninfo_out( "# ", outfile);
      mcdatainfo_out("# ", outfile, detector);
      /* output the 1D array columns */
      mcdetector_out_array_ascii(detector.m, detector.n, detector.p1, outfile, detector.istransposed);

      fclose(outfile);
    }
  ); /* MPI_MASTER */
  return(detector);

}  /* mcdetector_out_1D_ascii */

/*******************************************************************************
* mcdetector_out_2D_ascii: called by mcdetector_out_2D for ascii output
*******************************************************************************/
MCDETECTOR mcdetector_out_2D_ascii(MCDETECTOR detector)
{
  int exists=0;
  FILE *outfile = NULL;

  MPI_MASTER(
    /* Loop over array elements, writing to file. */
    /* Don't write if filename is NULL: mcnew_file handles this (return NULL) */
    outfile = mcnew_file(detector.filename, "dat", &exists);
    if(outfile)
    {
      /* write header only if file has just been created (not appending) */
      if (!exists) {
        /* Write data set information to simulation description file. */
        siminfo_out("\nbegin data\n"); // detector.filename
        mcdatainfo_out("  ", siminfo_file, detector);
        siminfo_out("end data\n");

        mcruninfo_out( "# ", outfile);
        mcdatainfo_out("# ", outfile,   detector);
      }
      /* Add # Data entry for any write to the file (e.g. via -USR2, see GitHub issue #2174 ) */
      fprintf(outfile, "# Data [%s/%s] %s:\n", detector.component, detector.filename, detector.zvar);
      mcdetector_out_array_ascii(detector.m, detector.n*detector.p, detector.p1,
        outfile, detector.istransposed);
      if (detector.p2) {
        fprintf(outfile, "# Errors [%s/%s] %s_err:\n", detector.component, detector.filename, detector.zvar);
        mcdetector_out_array_ascii(detector.m, detector.n*detector.p, detector.p2,
          outfile, detector.istransposed);
      }
      if (detector.p0) {
        fprintf(outfile, "# Events [%s/%s] N:\n", detector.component, detector.filename);
        mcdetector_out_array_ascii(detector.m, detector.n*detector.p, detector.p0,
          outfile, detector.istransposed);
      }
      fclose(outfile);

      if (!exists) {
        if (strcasestr(detector.format, "list"))
          printf("Events:   \"%s\"\n",
            strlen(detector.filename) ? detector.filename : detector.component);
      }
    } /* if outfile */
  ); /* MPI_MASTER */
  /* MPI list mode: rows from all nodes are written by the master in
     mcdetector_out_list_mpi (see mcdetector_out_2D_list) */
  return(detector);
} /* mcdetector_out_2D_ascii */

/*******************************************************************************
* strcpy_valid: makes a valid string for variable names.
*   copy 'original' into 'valid', replacing invalid characters by '_'
*   char arrays must be pre-allocated
*******************************************************************************/
static char *strcpy_valid(char *valid, char *original)
{
  long i;
  int  n=CHAR_BUF_LENGTH-1; /* max length of valid names, leaving room for '\0' */

  if (original == NULL || !strlen(original)) return(NULL);

  if (n > strlen(original)) n = strlen(original);
  else original += strlen(original)-n;
  strncpy(valid, original, n);

  for (i=0; i < n; i++)
  {
    if ( (valid[i] > 122)
      || (valid[i] < 32)
      || (strchr("!\"#$%&'()*+,-.:;<=>?@[\\]^`/ \n\r\t", valid[i]) != NULL) )
    {
      if (i) valid[i] = '_'; else valid[i] = 'm';
    }
  }
  valid[i] = '\0';

  return(valid);
} /* strcpy_valid */

/* end ascii output section ================================================= */







#ifdef USE_NEXUS

/* ========================================================================== */

/*         NeXus API subset (napi.h) on native HDF5, see mccode-r.h           */

/* ========================================================================== */

NXhandle nxhandle = NULL;

/* The open groups are a stack of HDF5 ids, so names are resolved by HDF5
   relative to the current group: no path buffers, and a failed open leaves
   the stack unchanged. At most one data set is open (napi semantics). */
#define MCNX_MAXDEPTH 32
struct mcnx_file { hid_t fid, d, g[MCNX_MAXDEPTH]; int depth; };
static int mcnx_quiet = 0; /* nesting depth of NXMDisableErrorReporting (napi5 did not nest) */

void NXMDisableErrorReporting(void) { mcnx_quiet++; }
void NXMEnableErrorReporting(void)  { if (mcnx_quiet) mcnx_quiet--; }

static NXstatus mcnx_error(const char *what, const char *name)
{
  if (!mcnx_quiet) fprintf(stderr, "NeXus error: %s '%s'\n", what, name ? name : "");
  return(NX_ERROR);
}

/* current group, the file id standing for the root group */
static hid_t mcnx_loc(struct mcnx_file *f) { return f->depth ? f->g[f->depth-1] : f->fid; }

static hid_t mcnx_type(int type)
{
  return type == NX_INT32 ? H5T_NATIVE_INT : type == NX_FLOAT64 ? H5T_NATIVE_DOUBLE : -1;
}

/* scalar attribute, replacing an existing one (napi5) */
static herr_t mcnx_attr(hid_t obj, const char *name, hid_t type, const void *data)
{
  hid_t  space = H5Screate(H5S_SCALAR), a;
  herr_t ret   = -1;
  if (H5Aexists_by_name(obj, ".", name, H5P_DEFAULT) > 0)
    H5Adelete_by_name(obj, ".", name, H5P_DEFAULT);
  a = H5Acreate_by_name(obj, ".", name, type, space, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);
  if (a >= 0) { ret = H5Awrite(a, type, data); H5Aclose(a); }
  H5Sclose(space);
  return(ret);
}

/* fixed-length string attribute without terminating NUL; HDF5 has no empty fixed strings */
static herr_t mcnx_attr_str(hid_t obj, const char *name, const char *value, size_t len)
{
  hid_t  t;
  herr_t ret;
  if (!len) return(-1);
  t = H5Tcopy(H5T_C_S1);
  H5Tset_size(t, len);
  ret = mcnx_attr(obj, name, t, value);
  H5Tclose(t);
  return(ret);
}

NXstatus NXopen(const char *filename, NXaccess am, NXhandle *h)
{
  struct mcnx_file *f = calloc(1, sizeof(*f));
  hid_t fapl;

  *h = NULL;
  if (!f) return(mcnx_error("out of memory opening", filename));
  H5Eset_auto2(H5E_DEFAULT, NULL, NULL); /* failures are reported here, as napi5 did */
  fapl = H5Pcreate(H5P_FILE_ACCESS);
  H5Pset_fclose_degree(fapl, H5F_CLOSE_STRONG); /* H5Fclose also closes ids left open */
  f->fid = am == NXACC_CREATE5 ? H5Fcreate(filename, H5F_ACC_TRUNC, H5P_DEFAULT, fapl)
                               : H5Fopen(filename, H5F_ACC_RDWR, fapl);
  H5Pclose(fapl);
  if (f->fid < 0) { free(f); return(mcnx_error("cannot open file", filename)); }
  if (am == NXACC_CREATE5) { /* root attributes, as written by napi5 */
    unsigned maj, min, rel;
    char     ver[32], date[64];
    time_t   t = time(NULL);
    size_t   n = strftime(date, sizeof(date), "%Y-%m-%dT%H:%M:%S%z", localtime(&t));
    if (n == 24) { memmove(date+23, date+22, 3); date[22] = ':'; n = 25; } /* +hhmm -> +hh:mm */
    H5get_libversion(&maj, &min, &rel);
    snprintf(ver, sizeof(ver), "%u.%u.%u", maj, min, rel);
    mcnx_attr_str(f->fid, "NeXus_version", "4.4.2", 5); /* ponytail: last napi version, kept for readers checking it */
    mcnx_attr_str(f->fid, "file_name",     filename, strlen(filename));
    mcnx_attr_str(f->fid, "HDF5_Version",  ver, strlen(ver));
    mcnx_attr_str(f->fid, "file_time",     date, n); /* no NX_class: the napi 4.4.3 builds in use never wrote it */
  }
  *h = f;
  return(NX_OK);
}

NXstatus NXclose(NXhandle *h)
{
  struct mcnx_file *f = *h;
  herr_t ret;
  if (!f) return(NX_ERROR);
  ret = H5Fclose(f->fid); /* closes open groups/data set too (H5F_CLOSE_STRONG) */
  free(f);
  *h = NULL;
  return(ret < 0 ? mcnx_error("cannot close file", NULL) : NX_OK);
}

NXstatus NXmakegroup(NXhandle h, const char *name, const char *nxclass)
{
  struct mcnx_file *f = h;
  hid_t  g = H5Gcreate2(mcnx_loc(f), name, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);
  herr_t ret;
  if (g < 0) return(mcnx_error("could not create group", name));
  ret = mcnx_attr_str(g, "NX_class", nxclass, strlen(nxclass));
  H5Gclose(g);
  return(ret < 0 ? mcnx_error("failed to store class of group", name) : NX_OK);
}

/* ponytail: the NX_class of the group is not checked against nxclass (napi5 did) */
NXstatus NXopengroup(NXhandle h, const char *name, const char *nxclass)
{
  struct mcnx_file *f = h;
  hid_t g;
  if (f->depth == MCNX_MAXDEPTH) return(mcnx_error("groups nested too deep at", name));
  g = H5Gopen2(mcnx_loc(f), name, H5P_DEFAULT);
  if (g < 0) return(mcnx_error("group does not exist", name));
  f->g[f->depth++] = g;
  return(NX_OK);
}

NXstatus NXclosegroup(NXhandle h)
{
  struct mcnx_file *f = h;
  if (!f->depth) return(mcnx_error("no group open to close", NULL)); /* napi5: silent */
  H5Gclose(f->g[--f->depth]);
  return(NX_OK);
}

NXstatus NXcompmakedata64(NXhandle h, const char *name, int type, int rank,
                          int64_t dims[], int comp, int64_t chunk[])
{
  struct mcnx_file *f = h;
  hsize_t cur[H5S_MAX_RANK], max[H5S_MAX_RANK], ch[H5S_MAX_RANK];
  hid_t   t, s, p, d;
  int     i, unlimited = 0;
  int     lzw   = comp == NX_COMP_LZW || comp/100 == NX_COMP_LZW;
  int     level = comp == NX_COMP_LZW ? 6 : comp % 100;
  double  bytes;

  if (!f->depth || rank < 1 || rank > H5S_MAX_RANK
   || (type != NX_CHAR && mcnx_type(type) < 0))
    return(mcnx_error("cannot create data set (no group, rank or type)", name));
  for (i = 0; i < rank; i++) {
    unlimited |= dims[i] <= 0;
    cur[i] = dims[i] > 0 ? dims[i] : 1;
    max[i] = dims[i] > 0 ? dims[i] : H5S_UNLIMITED;
    ch[i]  = chunk[i] > 0 ? chunk[i] : 1;
  }
  if (type == NX_CHAR) { /* napi5: the last dimension is the string length */
    t = H5Tcopy(H5T_C_S1);
    H5Tset_size(t, cur[rank-1]);
    cur[rank-1] = max[rank-1] = ch[rank-1] = 1;
  } else t = H5Tcopy(mcnx_type(type));
  p = H5Pcreate(H5P_DATASET_CREATE);
  if (lzw || unlimited) {
    /* HDF5 refuses chunks of 4 GiB or more: napi5 then lost the whole data set */
    for (bytes = H5Tget_size(t), i = 0; i < rank; i++) bytes *= ch[i];
    if (bytes >= 4294967295.0) ch[0] = ch[0]/(hsize_t)(bytes/4294967295.0 + 1) + 1;
    H5Pset_chunk(p, rank, ch);
    if (lzw) { H5Pset_shuffle(p); H5Pset_deflate(p, level); }
  }
  s = H5Screate_simple(rank, cur, max);
  d = H5Dcreate2(mcnx_loc(f), name, t, s, H5P_DEFAULT, p, H5P_DEFAULT);
  H5Sclose(s); H5Pclose(p); H5Tclose(t);
  if (d < 0) return(mcnx_error("could not create data set", name));
  H5Dclose(d);
  return(NX_OK);
}

NXstatus NXcompmakedata(NXhandle h, const char *name, int type, int rank, int dims[], int comp, int chunk[])
{
  int64_t d[H5S_MAX_RANK], c[H5S_MAX_RANK];
  int i;
  for (i = 0; i < rank && i < H5S_MAX_RANK; i++) { d[i] = dims[i]; c[i] = chunk[i]; }
  return(NXcompmakedata64(h, name, type, rank, d, comp, c));
}

NXstatus NXmakedata(NXhandle h, const char *name, int type, int rank, int dims[])
{
  return(NXcompmakedata(h, name, type, rank, dims, NX_COMP_NONE, dims));
}

NXstatus NXopendata(NXhandle h, const char *name)
{
  struct mcnx_file *f = h;
  if (f->d) H5Dclose(f->d);
  f->d = H5Dopen2(mcnx_loc(f), name, H5P_DEFAULT);
  if (f->d < 0) { f->d = 0; return(mcnx_error("data set not found", name)); }
  return(NX_OK);
}

NXstatus NXclosedata(NXhandle h)
{
  struct mcnx_file *f = h;
  if (!f->d) return(mcnx_error("no data set open to close", NULL));
  H5Dclose(f->d);
  f->d = 0;
  return(NX_OK);
}

/* write data with the type of the data set (napi5); only used with fixed-size data sets */
NXstatus NXputdata(NXhandle h, const void *data)
{
  struct mcnx_file *f = h;
  hid_t  t;
  herr_t ret;
  if (!f->d) return(mcnx_error("no data set open to write", NULL));
  t   = H5Dget_type(f->d);
  ret = H5Dwrite(f->d, t, H5S_ALL, H5S_ALL, H5P_DEFAULT, data);
  H5Tclose(t);
  return(ret < 0 ? mcnx_error("failure to write data", NULL) : NX_OK);
}

/* write a slab, extending unlimited dimensions as needed */
NXstatus NXputslab64(NXhandle h, const void *data, const int64_t start[], const int64_t size[])
{
  struct mcnx_file *f = h;
  hsize_t s0[H5S_MAX_RANK], n[H5S_MAX_RANK], ext[H5S_MAX_RANK], max[H5S_MAX_RANK];
  hid_t   fs, ms, t;
  herr_t  ret = -1;
  int     i, rank, grow = 0;

  if (!f->d) return(mcnx_error("no data set open to write", NULL));
  fs   = H5Dget_space(f->d);
  rank = H5Sget_simple_extent_dims(fs, ext, max);
  for (i = 0; i < rank; i++) {
    s0[i] = start[i]; n[i] = size[i];
    if (max[i] == H5S_UNLIMITED && s0[i] + n[i] > ext[i]) { ext[i] = s0[i] + n[i]; grow = 1; }
  }
  if (grow) { H5Sclose(fs); H5Dset_extent(f->d, ext); fs = H5Dget_space(f->d); }
  ms = H5Screate_simple(rank, n, NULL);
  t  = H5Dget_type(f->d);
  if (H5Sselect_hyperslab(fs, H5S_SELECT_SET, s0, NULL, n, NULL) >= 0)
    ret = H5Dwrite(f->d, t, ms, fs, H5P_DEFAULT, data);
  H5Tclose(t); H5Sclose(ms); H5Sclose(fs);
  return(ret < 0 ? mcnx_error("writing slab failed", NULL) : NX_OK);
}

/* attribute of the open data set, else of the current group (root included) */
NXstatus NXputattr(NXhandle h, const char *name, const void *data, int len, int type)
{
  struct mcnx_file *f = h;
  hid_t  obj = f->d ? f->d : mcnx_loc(f);
  herr_t ret = type == NX_CHAR ? mcnx_attr_str(obj, name, data, len > 0 ? len : 0)
             : mcnx_type(type) >= 0 ? mcnx_attr(obj, name, mcnx_type(type), data) : -1;
  return(ret < 0 ? mcnx_error("attribute cannot be created", name) : NX_OK);
}

NXstatus NXgetinfo64(NXhandle h, int *rank, int64_t dims[], int *type)
{
  struct mcnx_file *f = h;
  hsize_t d[H5S_MAX_RANK];
  hid_t   s, t;
  int     i;
  if (!f->d) return(mcnx_error("no data set open", NULL));
  s = H5Dget_space(f->d); t = H5Dget_type(f->d);
  *rank = H5Sget_simple_extent_dims(s, d, NULL);
  for (i = 0; i < *rank; i++) dims[i] = d[i];
  /* ponytail: only the types McCode writes; napi5 also mapped sizes/signedness */
  *type = H5Tget_class(t) == H5T_STRING ? NX_CHAR : H5Tget_class(t) == H5T_INTEGER ? NX_INT32 : NX_FLOAT64;
  H5Tclose(t); H5Sclose(s);
  return(NX_OK);
}

/* number of items in the current group; name/class only for the root (all McCode uses) */
NXstatus NXgetgroupinfo(NXhandle h, int *n, NXname name, NXname nxclass)
{
  struct mcnx_file *f = h;
  H5G_info_t info;
  if (H5Gget_info(mcnx_loc(f), &info) < 0) return(mcnx_error("cannot get group info", NULL));
  *n = (int)info.nlinks;
  strcpy(name,    f->depth ? "" : "root");
  strcpy(nxclass, f->depth ? "" : "NXroot");
  return(NX_OK);
}

NXstatus NXgetgroupID(NXhandle h, NXlink *link)
{
  struct mcnx_file *f = h;
  ssize_t len;
  if (!f->depth) return(NX_ERROR);
  len = H5Iget_name(f->g[f->depth-1], link->targetPath, sizeof(link->targetPath));
  if (len <= 0 || len >= (ssize_t)sizeof(link->targetPath))
    return(mcnx_error("group path too long to link", NULL));
  link->linkType = 0;
  return(NX_OK);
}

/* hard link to link->targetPath in the current group, and 'target' attribute on it */
NXstatus NXmakelink(NXhandle h, NXlink *link)
{
  struct mcnx_file *f = h;
  const char *item = strrchr(link->targetPath, '/');
  hid_t  obj;
  herr_t ret;
  if (!f->depth || !item) return(mcnx_error("cannot link", link->targetPath));
  H5Lcreate_hard(f->fid, link->targetPath, mcnx_loc(f), item+1, H5P_DEFAULT, H5P_DEFAULT); /* an existing link is kept (napi5) */
  obj = H5Oopen(f->fid, link->targetPath, H5P_DEFAULT);
  if (obj < 0) return(mcnx_error("link target does not exist", link->targetPath));
  ret = mcnx_attr_str(obj, "target", link->targetPath, strlen(link->targetPath));
  H5Oclose(obj);
  return(ret < 0 ? mcnx_error("cannot set link target", link->targetPath) : NX_OK);
}

/* name of the NXentry opened by mcinfo_out_nexus (used by mclist_vds_write) */
static char mcnxentry[CHAR_BUF_LENGTH] = "entry1";

/* ========================================================================== */

/*                               NeXus output                                 */

/* ========================================================================== */

#define nxprintf(...)    nxstr('d', __VA_ARGS__)
#define nxprintattr(...) nxstr('a', __VA_ARGS__)

/*******************************************************************************
* nxstr: output a tag=value data set (char) in NeXus/current group
*   the value is assembled with format and following arguments: a string
*   value must be passed as nxstr(.., "%s", value). Empty values are skipped.
*   type='d' -> data set
*        'a' -> attribute for current data set
*******************************************************************************/
static int nxstr(char type, NXhandle f, char *tag, char *format, ...)
{
  va_list ap;
  char   *value;
  int     len, ret;

  if (!tag || !format || !strlen(tag) || !strlen(format)) return(NX_OK);

  /* assemble the value string */
  va_start(ap, format);
  len = vsnprintf(NULL, 0, format, ap);
  va_end(ap);
  if (len <= 0) return(NX_OK);
  if (!(value = malloc(len+1))) return(NX_ERROR);
  va_start(ap, format);
  vsnprintf(value, len+1, format, ap);
  va_end(ap);

  if (type == 'd') {
    /* create/open/put/close data set */
    ret = NXmakedata(f, tag, NX_CHAR, 1, &len);
    if (ret == NX_OK && (ret = NXopendata(f, tag)) == NX_OK) {
      ret = NXputdata(f, value);
      NXclosedata(f);
    }
  } else
    ret = NXputattr(f, tag, value, len, NX_CHAR);
  free(value);
  return(ret);

} /* nxstr */

/*******************************************************************************
* mcinfo_readfile: read a full file into a string buffer which is allocated
*   Think to free the buffer after use.
* Used in: mcinfo_out_nexus (nexus)
*******************************************************************************/
char *mcinfo_readfile(char *filename)
{
  FILE *f = fopen(filename, "rb");
  if (!f) return(NULL);
  fseek(f, 0, SEEK_END);
  long fsize = ftell(f);
  char *string = fsize >= 0 && !fseek(f, 0, SEEK_SET) ? malloc(fsize + 1) : NULL;
  if (string) string[fread(string, 1, fsize, f)] = 0;
  fclose(f);
  return(string);
}

/*******************************************************************************
* mcinfo_out: output instrument/simulation groups in NeXus file
* Used in: siminfo_init (nexus)
*******************************************************************************/
static void mcinfo_out_nexus(NXhandle f)
{
  FILE  *fid;     /* for intrument source code/C/IDF */
  char  *buffer=NULL;
  time_t t     =time(NULL); /* for date */
  char   entry0[CHAR_BUF_LENGTH];
  int    count=0;
  char   name[CHAR_BUF_LENGTH];
  char   class[CHAR_BUF_LENGTH];

  if (!f || mcdisable_output_files) return;

  /* write NeXus NXroot attributes */
  /* automatically added: file_name, HDF5_Version, file_time, NeXus_version */
  nxprintattr(f, "creator",   "%s generated with " MCCODE_STRING, instrument_name);

  /* count the number of existing NXentry and create the next one */
  NXgetgroupinfo(f, &count, name, class);
  sprintf(entry0, "entry%i", count+1);
  strcpy(mcnxentry, entry0);

  /* create the main NXentry (mandatory in NeXus) */
  if (NXmakegroup(f, entry0, "NXentry") == NX_OK)
  if (NXopengroup(f, entry0, "NXentry") == NX_OK) {
    nxprintf(f, "program_name", MCCODE_STRING);
    nxprintf(f, "start_time", "%s", ctime(&t));
    nxprintf(f, "title", "%s%s%s simulation generated by instrument %s",
      dirname && strlen(dirname) ? dirname : ".", MC_PATHSEP_S, siminfo_name,
      instrument_name);
    nxprintattr(f, "program_name", MCCODE_STRING);
    nxprintattr(f, "instrument", "%s",   instrument_name);
    nxprintattr(f, "simulation",   "%s%s%s",
        dirname && strlen(dirname) ? dirname : ".", MC_PATHSEP_S, siminfo_name);

    /* write NeXus instrument group */
    if (NXmakegroup(f, "instrument", "NXinstrument") == NX_OK)
    if (NXopengroup(f, "instrument", "NXinstrument") == NX_OK) {
      int   i;
      char *string=NULL;

      /* write NeXus parameters(types) data =================================== */
      string = (char*)malloc(CHAR_BUF_LENGTH);
      if (string) {
        strcpy(string, "");
        for(i = 0; i < numipar; i++)
        {
          char ThisParam[CHAR_BUF_LENGTH];
          snprintf(ThisParam, CHAR_BUF_LENGTH, " %s(%s)", mcinputtable[i].name,
                  (*mcinputtypes[mcinputtable[i].type].parminfo)
                      (mcinputtable[i].name));
          if (strlen(string) + strlen(ThisParam) < CHAR_BUF_LENGTH)
            strcat(string, ThisParam);
        }
        nxprintattr(f, "Parameters", "%s",    string);
        free(string);
      }

      nxprintattr(f, "name", "%s",          instrument_name);
      nxprintf   (f, "name", "%s",          instrument_name);
      nxprintattr(f, "Source", "%s",        instrument_source);

      nxprintattr(f, "Trace_enabled", "%s", traceenabled ? "yes" : "no");
      nxprintattr(f, "Default_main", "%s",  defaultmain ?  "yes" : "no");
#ifdef MC_EMBEDDED_RUNTIME
      nxprintattr(f, "Embedded_runtime", "yes");
#else
      nxprintattr(f, "Embedded_runtime", "no");
#endif

      /* add instrument source code when available */
      buffer = mcinfo_readfile(instrument_source);
      if (buffer && strlen(buffer)) {
        long length=strlen(buffer);
        nxprintf (f, "description", "%s", buffer);
        NXopendata(f,"description");
        nxprintattr(f, "file_name", "%s", instrument_source);
        nxprintattr(f, "file_size", "%li", length);
        nxprintattr(f, "MCCODE_STRING", MCCODE_STRING);
        NXclosedata(f);
        nxprintf (f,"instrument_source", "%s " MCCODE_NAME " " MCCODE_PARTICLE " Monte Carlo simulation", instrument_name);
      } else
        nxprintf (f, "description", "File %s not found (instrument description %s is missing)",
          instrument_source, instrument_name);
      free(buffer);

      if (mcnexus_embed_idf) {
        /* add Mantid/IDF.xml when available */
        char *IDFfile=NULL;
        IDFfile = (char*)malloc(CHAR_BUF_LENGTH);
        sprintf(IDFfile,"%s%s",instrument_source,".xml");
        buffer = mcinfo_readfile(IDFfile);
        if (buffer && strlen(buffer)) {
          NXmakegroup (f, "instrument_xml", "NXnote");
          if (NXopengroup(f, "instrument_xml", "NXnote") == NX_OK) {
            nxprintf(f, "data", "%s", buffer);
            nxprintf(f, "description", "IDF.xml file found with instrument %s", instrument_source);
            nxprintf(f, "type", "text/xml");
            NXclosegroup(f); /* instrument_xml */
          }
        }
        free(buffer);
        free(IDFfile);
      }

      /* Add "components" entry */
      if (NXmakegroup(f, "components", "NXdata") == NX_OK) {
        NXopengroup(f, "components", "NXdata");
        nxprintattr(f, "description", "Component list for instrument %s",  instrument_name);
	NXclosegroup(f); /* components */
      } else {
	printf("Failed to create NeXus component hierarchy\n");
      }
      NXclosegroup(f); /* instrument */
    } /* NXinstrument */

    /* write NeXus simulation group */
    if (NXmakegroup(f, "simulation", "NXnote") == NX_OK)
    if (NXopengroup(f, "simulation", "NXnote") == NX_OK) {

      nxprintattr(f, "name",   "%s%s%s",
        dirname && strlen(dirname) ? dirname : ".", MC_PATHSEP_S, siminfo_name);

      nxprintf   (f, "name",      "%s",     siminfo_name);
      nxprintattr(f, "Format", "%s",    mcformat && strlen(mcformat) ? mcformat : MCCODE_NAME);
      nxprintattr(f, "URL",       "http://www.mccode.org");
      nxprintattr(f, "program",   MCCODE_STRING);
      nxprintattr(f, "Instrument", "%s",instrument_source);
      nxprintattr(f, "Trace", "%s",     mcdotrace ?     "yes" : "no");
      nxprintattr(f, "Gravitation", "%s",mcgravitation ? "yes" : "no");
      nxprintattr(f, "Seed",      "%li", mcseed);
      /* written before mccode_main splits the rays over MPI nodes */
      nxprintattr(f, "Ncount_requested", "%llu", mcget_ncount());
      nxprintattr(f, "Directory", "%s", dirname ? dirname : "");
    #ifdef USE_MPI
      if (mpi_node_count > 1)
        nxprintf(f, "Nodes", "%i",        mpi_node_count);
    #endif

      /* output parameter string ================================================ */
      if (NXmakegroup(f, "Param", "NXparameters") == NX_OK) {
	NXopengroup(f,"Param", "NXparameters");
        int i;
        char string[CHAR_BUF_LENGTH];
        for(i = 0; i < numipar; i++) {
          if (mcget_run_num() || (mcinputtable[i].val && strlen(mcinputtable[i].val))) {
            if (mcinputtable[i].par == NULL)
              snprintf(string, CHAR_BUF_LENGTH, "%s", (mcinputtable[i].val ? mcinputtable[i].val : ""));
            else
              (*mcinputtypes[mcinputtable[i].type].printer)(string, mcinputtable[i].par);

            nxprintf(f,  mcinputtable[i].name, "%s", string);
            nxprintattr(f, mcinputtable[i].name, "%s", string);
          }
        }
        NXclosegroup(f); /* Param */
      } /* NXparameters */
      NXclosegroup(f); /* simulation */
    } /* NXsimulation */

    /* create a group to hold all links for all monitors */
    NXmakegroup(f, "data", "NXdetector");

    /* leave the NXentry opened (closed at exit) */
  } /* NXentry */
} /* mcinfo_out_nexus */

/*******************************************************************************
* Runtime capture of component SETTING parameter values (NeXus only)
*
* mccomp_param_nexus() only receives the literal parameter expressions from the
* instrument file. To also store the numerical value present at the end of
* INITIALIZE, the runtime keeps a small registry, filled from the existing
* (generated) calls in _<comp>_setpos():
*
*   mccomp_placement_type_nexus() -> mcrt_register_comp()  (instance + type)
*   mccomp_param_nexus()          -> mcrt_register_param() (one per SETTING par)
*
* The parameter struct base comes from the generated _getvar_parameters(name).
* Member offsets are reconstructed from the order of the calls and the type
* strings, following the struct layout written by cogen_comp_declare():
*   - SETTING parameters come first, in set_par order (= order of the calls)
*   - int -> int, char* -> char[16384], char -> char, double -> double (symbol),
*     MCNUM -> double, MCNUM* (vector) or MCNUM[n] (static {..} vector, sized
*     from the FIRST instance of the component type)
*   - mccode-antlr writes the same layout with other type strings: "char *",
*     "double" for MCNUM and "double*" for vectors, where a literal vector
*     "a,b,c" is a calloc'ed double* holding those elements
*     Type strings are compared with whitespace removed.
* The layout is validated at setpos time (strings by content, numbers when the
* literal is a plain number); mismatching instances are not reported.
*
* mccomp_param_runtime_nexus_all(), called from mccode_main() after init(),
* adds 'runtime_value' and 'runtime_value_status' attributes to
*   entry<N>/instrument/components/NNNN_<comp>/parameters/<par>
*******************************************************************************/

/* MUST match the char[16384] declaration of string parameters in
   cogen_comp_declare() (mccode/src/cogen.c.in) */
#ifndef MCCODE_COMP_STRING_PAR_LEN
#define MCCODE_COMP_STRING_PAR_LEN 16384
#endif

enum mcrtpar_kind {
  MCRTPAR_INT, MCRTPAR_STRING, MCRTPAR_CHAR, MCRTPAR_DOUBLE,
  MCRTPAR_VECTOR_PTR, MCRTPAR_VECTOR_ARR, MCRTPAR_UNKNOWN
};

struct mcrtcomp_struct {
  char  *nexuscomp;     /* e.g. 0003_Mon      */
  char  *name;          /* e.g. Mon           */
  char  *comptype;      /* e.g. PSD_monitor   */
  void  *base;          /* &_Mon_var._parameters */
  size_t next_offset;   /* running offset while registering pars */
  long   first_of_type; /* registry index of first instance of comptype */
  int    n_checked;     /* number of successful layout checks */
  int    n_failed;      /* number of failed layout checks */
  int    unknown_type;  /* a parameter type could not be mapped */
};

struct mcrtpar_struct {
  long   comp;          /* index in mcrtcomp_list */
  char  *parameter;
  char  *value;         /* literal (or string value) from setpos */
  int    kind;
  size_t offset;
  long   nelem;         /* for MCRTPAR_VECTOR_ARR, and MCRTPAR_VECTOR_PTR from a literal */
};

static struct mcrtcomp_struct *mcrtcomp_list  = NULL;
static long                    mcrtcomp_num   = 0;
static long                    mcrtcomp_alloc = 0;
static struct mcrtpar_struct  *mcrtpar_list   = NULL;
static long                    mcrtpar_num    = 0;
static long                    mcrtpar_alloc  = 0;

/* portable alignment probes */
struct mcrt_align_int { char c; int     t; };
struct mcrt_align_dbl { char c; double  t; };
struct mcrt_align_ptr { char c; double *t; };
#define MCRT_ALIGN_INT offsetof(struct mcrt_align_int, t)
#define MCRT_ALIGN_DBL offsetof(struct mcrt_align_dbl, t)
#define MCRT_ALIGN_PTR offsetof(struct mcrt_align_ptr, t)

static char *mcrt_strdup(const char *s)
{
  char  *d;
  size_t n;
  if (!s) s = "";
  n = strlen(s) + 1;
  d = (char *)malloc(n);
  if (d) memcpy(d, s, n);
  return d;
}

/* mirrors parse_curlybrackets_vector() in cogen.c.in, which sizes MCNUM[n] */
static long mcrt_parse_curly(const char *string, double *values, long maxn)
{
  const char *s = string;
  char *r;
  long vidx = 0;
  if (!s) return 0;
  while (*s != '\0') {
    double val;
    if (*s == ' ' || *s == ',' || *s == '{') { ++s; continue; }
    if (*s == '}') return vidx;
    val = strtod(s, &r);
    if (values && vidx < maxn) values[vidx] = val;
    ++vidx;
    if (*r == '\0') return vidx;
    s = r + 1;
  }
  return vidx;
}

/* plain numeric literal check: only digits/sign/dot start, no identifiers */
static int mcrt_numeric_start(const char *s)
{
  while (*s && isspace((unsigned char)*s)) s++;
  if (*s == '+' || *s == '-') s++;
  return (isdigit((unsigned char)*s) || (*s == '.' && isdigit((unsigned char)s[1])));
}

static int mcrt_literal_double(const char *s, double *v)
{
  char *end;
  if (!s || !mcrt_numeric_start(s)) return 0;
  errno = 0;
  *v = strtod(s, &end);
  while (*end && isspace((unsigned char)*end)) end++;
  return (*end == '\0' && errno == 0);
}

static int mcrt_literal_long(const char *s, long *v)
{
  char *end;
  if (!s || !mcrt_numeric_start(s)) return 0;
  errno = 0;
  *v = strtol(s, &end, 0); /* base 0: C literal semantics (0x.., 0..) */
  while (*end && isspace((unsigned char)*end)) end++;
  return (*end == '\0' && errno == 0);
}

/* shortest of %.15g/%.17g that reads back to exactly the same double */
static void mcrt_format_double(char *buf, size_t n, double v)
{
  snprintf(buf, n, "%.15g", v);
  if (strtod(buf, NULL) != v) snprintf(buf, n, "%.17g", v);
}

/* non-zero subnormal: what a heap/static pointer typically looks like as a double */
static int mcrt_looks_like_pointer(double v)
{
  uint64_t bits;
  memcpy(&bits, &v, sizeof(bits));
  return (((bits >> 52) & 0x7ff) == 0) && ((bits & 0xfffffffffffffULL) != 0);
}

static void mcrt_register_comp(char *nexuscomp, char *comptype)
{
  struct mcrtcomp_struct *c;
  long i;
  char *n;

  if (!nexuscomp || !comptype) return;
  if (mcrtcomp_num >= mcrtcomp_alloc) {
    long na = mcrtcomp_alloc ? 2*mcrtcomp_alloc : 64;
    struct mcrtcomp_struct *tmp = realloc(mcrtcomp_list, na*sizeof(*tmp));
    if (!tmp) return;
    mcrtcomp_list = tmp; mcrtcomp_alloc = na;
  }
  c = &mcrtcomp_list[mcrtcomp_num];
  memset(c, 0, sizeof(*c));
  c->nexuscomp = mcrt_strdup(nexuscomp);
  c->comptype  = mcrt_strdup(comptype);
  /* strip the 4-digit 'NNNN_' prefix written by cogen_comp_setpos() */
  n = nexuscomp;
  if (strlen(n) > 5 && isdigit((unsigned char)n[0]) && isdigit((unsigned char)n[1])
      && isdigit((unsigned char)n[2]) && isdigit((unsigned char)n[3]) && n[4] == '_')
    n += 5;
  c->name = mcrt_strdup(n);
  c->base = c->name ? _getvar_parameters(c->name) : NULL;
  c->first_of_type = mcrtcomp_num;
  for (i = 0; i < mcrtcomp_num; i++)
    if (!strcmp(mcrtcomp_list[i].comptype, c->comptype)) {
      c->first_of_type = mcrtcomp_list[i].first_of_type;
      break;
    }
  mcrtcomp_num++;
}

/* literal of the same parameter for the first instance of this comp type */
static const char *mcrt_first_instance_literal(long compidx, const char *parameter, const char *own)
{
  long i, first = mcrtcomp_list[compidx].first_of_type;
  if (first == compidx) return own;
  for (i = 0; i < mcrtpar_num; i++)
    if (mcrtpar_list[i].comp == first && !strcmp(mcrtpar_list[i].parameter, parameter))
      return mcrtpar_list[i].value;
  return own;
}

static void mcrt_register_param(char *nexuscomp, char *parameter, char *defval,
                                char *value, char *type)
{
  struct mcrtcomp_struct *c = NULL;
  struct mcrtpar_struct  *p;
  long   ci;
  size_t size = 0, align = 1, i, j = 0;
  char   t[32];

  if (!nexuscomp || !parameter || !type) return;
  for (ci = mcrtcomp_num-1; ci >= 0; ci--)
    if (!strcmp(mcrtcomp_list[ci].nexuscomp, nexuscomp)) { c = &mcrtcomp_list[ci]; break; }
  if (!c) return;

  if (mcrtpar_num >= mcrtpar_alloc) {
    long na = mcrtpar_alloc ? 2*mcrtpar_alloc : 256;
    struct mcrtpar_struct *tmp = realloc(mcrtpar_list, na*sizeof(*tmp));
    if (!tmp) return;
    mcrtpar_list = tmp; mcrtpar_alloc = na;
  }
  p = &mcrtpar_list[mcrtpar_num];
  memset(p, 0, sizeof(*p));
  p->comp      = ci;
  p->parameter = mcrt_strdup(parameter);
  p->value     = mcrt_strdup(value);

  /* type string without whitespace: mccode-antlr writes e.g. "char *" */
  for (i = 0; type[i] && j < sizeof(t)-1; i++)
    if (!isspace((unsigned char)type[i])) t[j++] = type[i];
  t[j] = '\0';

  /* map type string (instr_formal_type_names_real in cogen.c.in) to kind/size */
  if (!strcmp(t, "int")) {
    p->kind = MCRTPAR_INT;    size = sizeof(int);    align = MCRT_ALIGN_INT;
  } else if (!strcmp(t, "char*")) {
    p->kind = MCRTPAR_STRING; size = MCCODE_COMP_STRING_PAR_LEN; align = 1;
  } else if (!strcmp(t, "char")) {
    p->kind = MCRTPAR_CHAR;   size = 1;              align = 1;
  } else if (!strcmp(t, "double")) {
    p->kind = MCRTPAR_DOUBLE; size = sizeof(double); align = MCRT_ALIGN_DBL;
  } else if (!strcmp(t, "double*")) {
    /* mccode-antlr vector: a literal "a,b,c" was calloc'ed with that many elements */
    p->kind = MCRTPAR_VECTOR_PTR; size = sizeof(double*); align = MCRT_ALIGN_PTR;
    if (p->value && mcrt_numeric_start(p->value))
      p->nelem = mcrt_parse_curly(p->value, NULL, 0);
  } else if (!strcmp(t, "MCNUM")) {
    /* double, vector pointer or static vector: all share this type string */
    const char *first = mcrt_first_instance_literal(ci, parameter, p->value);
    if (first && first[0] == '{') {
      p->kind  = MCRTPAR_VECTOR_ARR;
      p->nelem = mcrt_parse_curly(first, NULL, 0);
      size = p->nelem*sizeof(double); align = MCRT_ALIGN_DBL;
    } else if ((defval && !strcmp(defval, "NULL"))
            || (p->value && (!strcmp(p->value, "NULL") || p->value[0] == '&'))) {
      p->kind = MCRTPAR_VECTOR_PTR; size = sizeof(double*); align = MCRT_ALIGN_PTR;
    } else {
      p->kind = MCRTPAR_DOUBLE; size = sizeof(double); align = MCRT_ALIGN_DBL;
    }
  } else {
    p->kind = MCRTPAR_UNKNOWN;
    c->unknown_type = 1;
  }

  p->offset = (c->next_offset + align - 1) / align * align;
  c->next_offset = p->offset + size;
  mcrtpar_num++;

  /* validate reconstructed layout against the values just assigned in setpos */
  if (!c->base || c->unknown_type) return;
  {
    char *addr = (char *)c->base + p->offset;
    switch (p->kind) {
      case MCRTPAR_STRING: {
        const char *expect = value ? value : "";
        if (strncmp(addr, expect, MCCODE_COMP_STRING_PAR_LEN-1)) c->n_failed++;
        else c->n_checked++;
        break;
      }
      case MCRTPAR_INT: {
        long l; int iv;
        memcpy(&iv, addr, sizeof(int));
        if (mcrt_literal_long(p->value, &l)) {
          if ((long)iv == l) c->n_checked++; else c->n_failed++;
        }
        break;
      }
      case MCRTPAR_DOUBLE: {
        double d, v;
        memcpy(&v, addr, sizeof(double));
        if (mcrt_literal_double(p->value, &d)) {
          if (v == d) c->n_checked++; else c->n_failed++;
        } else if (p->value && !strcmp(p->value, "UNSET")) {
          /* UNSET is a NaN with a specific payload: a strong layout check */
          if (is_unset(v)) c->n_checked++; else c->n_failed++;
        } else if (mcrt_looks_like_pointer(v)) {
          p->kind = MCRTPAR_VECTOR_PTR; /* same size and alignment on LP64/LLP64 */
        }
        break;
      }
      case MCRTPAR_VECTOR_ARR:
      case MCRTPAR_VECTOR_PTR: {
        char *data = addr;
        if (p->kind == MCRTPAR_VECTOR_PTR) {
          double *ptr;
          memcpy(&ptr, addr, sizeof(ptr));
          data = (char *)ptr;
        }
        if (data && p->value && (p->value[0] == '{' || mcrt_numeric_start(p->value)) && p->nelem > 0) {
          long k, n;
          double *vals = calloc(p->nelem, sizeof(double));
          if (vals) {
            int ok = 1;
            n = mcrt_parse_curly(p->value, vals, p->nelem);
            if (n > p->nelem) n = p->nelem;
            for (k = 0; k < n; k++) {
              double v;
              memcpy(&v, data + k*sizeof(double), sizeof(double));
              if (v != vals[k]) ok = 0;
            }
            if (ok) c->n_checked++; else c->n_failed++;
            free(vals);
          }
        }
        break;
      }
      default: break; /* CHAR: not checkable */
    }
  }
}

/* write runtime_value/runtime_value_status into an existing parameter NXnote */
static void mcrt_write_attrs(NXhandle f, char *nexuscomp, char *parameter,
                             const char *value, const char *status)
{
  NXMDisableErrorReporting();
  if (NXopengroup(f, "instrument", "NXinstrument") == NX_OK) {
    if (NXopengroup(f, "components", "NXdata") == NX_OK) {
      if (NXopengroup(f, nexuscomp, "NXdata") == NX_OK) {
        if (NXopengroup(f, "parameters", "NXdata") == NX_OK) {
          if (NXopengroup(f, parameter, "NXnote") == NX_OK) {
            /* zero-length attributes are not supported: omit empty values */
            if (value && strlen(value))
              NXputattr(f, "runtime_value", (void *)value, strlen(value), NX_CHAR);
            NXputattr(f, "runtime_value_status", (void *)status, strlen(status), NX_CHAR);
            NXclosegroup(f); /* parameter */
          }
          NXclosegroup(f);   /* parameters */
        }
        NXclosegroup(f);     /* component */
      }
      NXclosegroup(f);       /* components */
    }
    NXclosegroup(f);         /* instrument */
  }
  NXMEnableErrorReporting();
}

static void mcrt_free_registry(void)
{
  long i;
  for (i = 0; i < mcrtpar_num; i++) {
    free(mcrtpar_list[i].parameter); free(mcrtpar_list[i].value);
  }
  for (i = 0; i < mcrtcomp_num; i++) {
    free(mcrtcomp_list[i].nexuscomp); free(mcrtcomp_list[i].name);
    free(mcrtcomp_list[i].comptype);
  }
  free(mcrtpar_list);  mcrtpar_list  = NULL; mcrtpar_num  = mcrtpar_alloc  = 0;
  free(mcrtcomp_list); mcrtcomp_list = NULL; mcrtcomp_num = mcrtcomp_alloc = 0;
}

/*******************************************************************************
* mccomp_param_runtime_nexus_all: write post-INIT values of all registered
*   component SETTING parameters. Called from mccode_main() after init().
*   requires: NXentry to be opened
*******************************************************************************/
void mccomp_param_runtime_nexus_all(NXhandle f)
{
  long i;

  if (!f || mcdisable_output_files) { mcrt_free_registry(); return; }

  for (i = 0; i < mcrtcomp_num; i++)
    if (mcrtcomp_list[i].n_failed) {
      fprintf(stderr, "Warning: NeXus runtime parameter values not stored for component %s=%s() "
              "(parameter layout check failed %i times) (mccomp_param_runtime_nexus_all)\n",
              mcrtcomp_list[i].name, mcrtcomp_list[i].comptype, mcrtcomp_list[i].n_failed);
    }

  for (i = 0; i < mcrtpar_num; i++) {
    struct mcrtpar_struct  *p = &mcrtpar_list[i];
    struct mcrtcomp_struct *c = &mcrtcomp_list[p->comp];
    const char *status = NULL;
    char  num[64];
    char *buffer = NULL;
    const char *strval = NULL;

    if (!c->base)              status = "unsupported:no-instance";
    else if (c->unknown_type)  status = "unsupported:unknown-type";
    else if (c->n_failed)      status = "layout-mismatch";
    else {
      char *addr = (char *)c->base + p->offset;
      switch (p->kind) {
        case MCRTPAR_INT: {
          int iv; memcpy(&iv, addr, sizeof(int));
          snprintf(num, sizeof(num), "%d", iv); strval = num;
          break;
        }
        case MCRTPAR_CHAR:
          snprintf(num, sizeof(num), "%d", (int)*addr); strval = num;
          break;
        case MCRTPAR_STRING: {
          size_t len = 0;
          while (len < MCCODE_COMP_STRING_PAR_LEN-1 && addr[len]) len++;
          buffer = malloc(len+1);
          if (buffer) { memcpy(buffer, addr, len); buffer[len] = '\0'; strval = buffer; }
          break;
        }
        case MCRTPAR_DOUBLE: {
          double v; memcpy(&v, addr, sizeof(double));
          if (mcrt_looks_like_pointer(v))
            status = "unsupported:pointer";
          else {
            if (is_unset(v)) strcpy(num, "UNSET");
            else mcrt_format_double(num, sizeof(num), v);
            strval = num;
          }
          break;
        }
        case MCRTPAR_VECTOR_ARR:
        case MCRTPAR_VECTOR_PTR: {
          long k;
          size_t blen = (size_t)p->nelem*32 + 4;
          if (p->kind == MCRTPAR_VECTOR_PTR) {
            /* only mccode-antlr literal vectors have a known length */
            double *ptr;
            memcpy(&ptr, addr, sizeof(ptr));
            addr = (char *)ptr;
            if (!addr || p->nelem <= 0) { status = "unsupported:pointer"; break; }
          }
          buffer = malloc(blen);
          if (buffer) {
            size_t pos = 0;
            pos += snprintf(buffer+pos, blen-pos, "{");
            for (k = 0; k < p->nelem; k++) {
              double v; char elem[32];
              memcpy(&v, addr + k*sizeof(double), sizeof(double));
              mcrt_format_double(elem, sizeof(elem), v);
              pos += snprintf(buffer+pos, blen-pos, "%s%s", k ? ", " : "", elem);
            }
            snprintf(buffer+pos, blen-pos, "}");
            strval = buffer;
          }
          break;
        }
        default:
          status = "unsupported:unknown-type";
      }
      if (!status) status = c->n_checked ? "ok" : "unverified";
    }
    mcrt_write_attrs(f, c->nexuscomp, p->parameter, strval, status);
    free(buffer);
  }
  mcrt_free_registry();
} /* mccomp_param_runtime_nexus_all */

/*******************************************************************************
* mccomp_placement_type_nexus:
*   Places
*    - absolute (3x1) position
*    - absolute (3x3) rotation
*    - type / class of component instance into attributes under
*     entry<N>/instrument/compname
*   requires: NXentry to be opened
*******************************************************************************/
static void mccomp_placement_type_nexus(NXhandle nxhandle, char* component, Coords position, Rotation rotation, char* comptype)
{
  /* open NeXus instrument group */

  #ifdef USE_NEXUS
  if(nxhandle) {
    mcrt_register_comp(component, comptype); /* for post-INIT runtime values */
    if (NXopengroup(nxhandle, "instrument", "NXinstrument") == NX_OK) {
      if (NXopengroup(nxhandle, "components", "NXdata") == NX_OK) {
	if (NXmakegroup(nxhandle, component, "NXdata") == NX_OK) {
	  if (NXopengroup(nxhandle, component, "NXdata") == NX_OK) {
	    int64_t pdims[3]; pdims[0]=3; pdims[1]=0; pdims[2]=0;
	    if (NXcompmakedata64(nxhandle, "Position", NX_FLOAT64, 1, pdims, NX_COMPRESSION, pdims) == NX_OK) {
	      if (NXopendata(nxhandle, "Position") == NX_OK) {
		double pos[3]; coords_get(position, &pos[0], &pos[1], &pos[2]);
		if (NXputdata (nxhandle, pos) == NX_OK) {
		  NXclosedata(nxhandle);
		} else {
		  fprintf(stderr, "COULD NOT PUT Position field for component %s\n",component);
		}
	      } else {
		fprintf(stderr, "Warning: could not open Position field for component %s\n",component);
	      }
	    }
	    int64_t rdims[3]; rdims[0]=3; rdims[1]=3; rdims[2]=0;
	    if (NXcompmakedata64(nxhandle, "Rotation", NX_FLOAT64, 2, rdims, NX_COMPRESSION, rdims) == NX_OK) {
	      if (NXopendata(nxhandle, "Rotation") == NX_OK) {
		if (NXputdata (nxhandle, rotation) == NX_OK) {
		  NXclosedata(nxhandle);
		} else {
		  fprintf(stderr, "COULD NOT PUT Rotation field for component %s\n",component);
		}
	      } else {
		fprintf(stderr, "Warning: could not open Rotation field for component %s\n",component);
	      }
	    }
	    nxprintf(nxhandle, "Component_type", "%s", comptype ? comptype : "");
	    NXclosegroup(nxhandle); // component
	  } else {
	    printf("FAILED to open comp data group %s\n",component);
	  }
	} else {
	  printf("FAILED to create comp data group %s\n",component);
	}
	NXclosegroup(nxhandle); // components
      } else {
	printf("Failed to open NeXus component hierarchy\n");
      }
      NXclosegroup(nxhandle); // instrument
    } else {
      printf("Failed to open NeXus instrument hierarchy\n");
    }
  } else {
    fprintf(stderr,"NO NEXUS FILE\n");
  }
  #endif
} /* mccomp_placement_nexus */

/*******************************************************************************
* mccomp_param_nexus:
*   Output parameter/value pair for component instance into
*   the attribute
*     entry<N>/instrument/compname/parameter
*   requires: NXentry to be opened
*******************************************************************************/
static void mccomp_param_nexus(NXhandle nxhandle, char* component, char* parameter, char* defval, char* value, char* type)
{
  /* open NeXus instrument group */

  #ifdef USE_NEXUS
  if(nxhandle) {
    mcrt_register_param(component, parameter, defval, value, type); /* for post-INIT runtime values */
    if (NXopengroup(nxhandle, "instrument", "NXinstrument") == NX_OK) {
      if (NXopengroup(nxhandle, "components", "NXdata") == NX_OK) {
	if (NXopengroup(nxhandle, component, "NXdata") == NX_OK) {
	  NXMDisableErrorReporting(); /* inactivate NeXus error messages, as creation may fail */
	  NXmakegroup(nxhandle, "parameters", "NXdata");
	  NXMEnableErrorReporting();  /* re-enable NeXus error messages */
	  if (NXopengroup(nxhandle, "parameters", "NXdata") == NX_OK) {
	    NXmakegroup(nxhandle, parameter, "NXnote");
	    if (NXopengroup(nxhandle, parameter, "NXnote") == NX_OK) {
	      nxprintattr(nxhandle, "type", "%s", type ? type : "");
	      nxprintattr(nxhandle, "default", "%s",  defval ? defval : "");
	      nxprintattr(nxhandle, "value", "%s",  value ? value : "");
	      NXclosegroup(nxhandle); // parameter
	    } else {
	      printf("FAILED to open parameters %s data group \n",parameter);
	    }
	    NXclosegroup(nxhandle); // "parameters"
	  } else {
	    printf("FAILED to open comp/parameters data group \n");
	  }
	  NXclosegroup(nxhandle); // component
	  } else {
	  printf("FAILED to open comp data group %s\n",component);
	}
	NXclosegroup(nxhandle); // components
      } else {
	printf("Failed to open NeXus component hierarchy\n");
      }
      NXclosegroup(nxhandle); // instrument
    } else {
      printf("Failed to open NeXus instrument hierarchy\n");
    }
  } else {
    fprintf(stderr,"NO NEXUS FILE\n");
  }
#endif
} /* mccomp_param_nexus */

/*******************************************************************************
* mcdatainfo_out_nexus: output detector header
*   mcdatainfo_out_nexus(detector) create group and write info to NeXus data file
*   open data:NXdetector then filename:NXdata and write headers/attributes
*   requires: NXentry to be opened
*******************************************************************************/
static void
mcdatainfo_out_nexus(NXhandle f, MCDETECTOR detector)
{
  char data_name[CHAR_BUF_LENGTH];
  if (!f || !detector.m || mcdisable_output_files) return;

  strcpy_valid(data_name,
    strlen(detector.filename) ?
      detector.filename : detector.component);

  /* the NXdetector group has been created in mcinfo_out_nexus (siminfo_init) */
  if (NXopengroup(f, "instrument", "NXinstrument") == NX_OK) {
    if (NXopengroup(f, "components", "NXdata") == NX_OK) {
      NXMDisableErrorReporting(); /* inactivate NeXus error messages, as creation may fail */
      NXmakegroup(f, detector.nexuscomp, "NXdata");
      if (NXopengroup(f, detector.nexuscomp, "NXdata") == NX_OK) {
	NXmakegroup(f, "output", "NXdetector");
	if (NXopengroup(f, "output", "NXdetector") == NX_OK) {
	  if (NXmakegroup(f, data_name, "NXdata") == NX_OK) {
	    if (NXopengroup(f, data_name, "NXdata") == NX_OK) {
	      /* output metadata (as attributes) ======================================== */
	      nxprintattr(f, "Date", "%s",       detector.date);
	      nxprintattr(f, "type", "%s",       detector.type);
	      nxprintattr(f, "Source", "%s",     detector.instrument);
	      nxprintattr(f, "component", "%s",  detector.component);
	      nxprintattr(f, "position", "%s",   detector.position);

	      nxprintattr(f, "title", "%s",      detector.title);
	      nxprintattr(f, !mcget_run_num() || mcget_run_num() >= mcget_ncount() ?
			  "Ncount" :
			  "ratio", "%s",  detector.ncount);
	      nxprintattr(f, "mean", "%s", detector.ismean ? "yes" : "no");

	      if (strlen(detector.filename)) {
		nxprintattr(f, "filename", "%s", detector.filename);
	      }

	      nxprintattr(f, "statistics", "%s", detector.statistics);
	      nxprintattr(f, "signal", "%s",     detector.signal);
	      nxprintattr(f, "values", "%s",     detector.values);

	      if (detector.rank >= 1)
		{
		  nxprintattr(f, "xvar", "%s",     detector.xvar);
		  nxprintattr(f, "yvar", "%s",     detector.yvar);
		  nxprintattr(f, "xlabel", "%s",   detector.xlabel);
		  nxprintattr(f, "ylabel", "%s",   detector.ylabel);
		  if (detector.rank > 1) {
		    nxprintattr(f, "zvar", "%s",   detector.zvar);
		    nxprintattr(f, "zlabel", "%s", detector.zlabel);
		  }
		}

	      nxprintattr(f, abs(detector.rank)==1 ?
			  "xlimits" :
			  "xylimits", "%s", detector.limits);
	      nxprintattr(f, "variables", "%s",
			  strcasestr(detector.format, "list") ? detector.ylabel : detector.variables);

	      NXclosegroup(f); // data_name
	    }
	  }
	  NXclosegroup(f); // output
	}
	NXclosegroup(f); // detector.nexuscomp
      }
      NXclosegroup(f); // components
    }
    NXMEnableErrorReporting();  /* re-enable NeXus error messages */
    NXclosegroup(f); // instrument
  } /* NXdetector (instrument) */ 
} /* mcdatainfo_out_nexus */

/*******************************************************************************
* mcdetector_out_axis_nexus: write detector axis into current NXdata
*   requires: NXdata to be opened
*******************************************************************************/
int mcdetector_out_axis_nexus(NXhandle f, char *label, char *var, int rank, long length, double min, double max)
{
  if (!f || length <= 1 || mcdisable_output_files || max == min) return(NX_OK);
  else {
    double *axis;
    axis=malloc(sizeof(double)*length);
    if (!axis ) {
      printf("Fatal memory error allocating NeXus axis of length %li, exiting!\n", length);
      return(NX_ERROR);
    }
    char *valid;
    valid=malloc(sizeof(char)*CHAR_BUF_LENGTH);
    if (!valid ) {
      printf("Fatal memory error allocating label axis of length %i, exiting!\n", CHAR_BUF_LENGTH);
      free(axis);
      return(NX_ERROR);
    }
    int dim=(int)length;
    int i;
    int nprimary=1;
    /* create an axis from [min:max] */
    for(i = 0; i < length; i++)
      axis[i] = min+(max-min)*(i+0.5)/length;
    /* create the data set */
    strcpy_valid(valid, label);
    NXMDisableErrorReporting(); /* exists when a list buffer was flushed before */
    NXcompmakedata(f, valid, NX_FLOAT64, 1, &dim, NX_COMPRESSION, &dim);
    NXMEnableErrorReporting();
    /* open it */
    if (NXopendata(f, valid) != NX_OK) {
      fprintf(stderr, "Warning: could not open axis rank %i '%s' (NeXus)\n",
        rank, valid);
      free(axis);
      free(valid);
      return(NX_ERROR);
    }
    /* put the axis and its attributes */
    NXputdata  (f, axis);
    nxprintattr(f, "long_name", "%s",  label);
    nxprintattr(f, "short_name", "%s", var);
    NXputattr  (f, "axis",       &rank,     1, NX_INT32);
    nxprintattr(f, "units", "%s",      var);
    NXputattr  (f, "primary",    &nprimary, 1, NX_INT32);
    NXclosedata(f);
    free(axis);
    free(valid);
    return(NX_OK);
  }
} /* mcdetector_out_axis_nexus */

/*******************************************************************************
* mcdetector_out_array_nexus: write detector array into current NXdata (1D,2D)
*   requires: NXdata to be opened
*******************************************************************************/
int mcdetector_out_array_nexus(NXhandle f, char *part, double *data, MCDETECTOR detector)
{

  int64_t dims[3]={detector.m,detector.n,detector.p};  /* number of elements to write */
  int64_t fulldims[3]={detector.m,detector.n,detector.p};
  int signal=1;
  int exists=0;
  int64_t current_dims[3]={0,0,0};
  int ret=NX_OK;

  if (!f || !data || !detector.m || mcdisable_output_files) return(NX_OK);

  /* when this is a list, we set 1st dimension to NX_UNLIMITED for creation */
  if (strcasestr(detector.format, "list")) fulldims[0] = NX_UNLIMITED;

  /* create the data set in NXdata group */
  NXMDisableErrorReporting(); /* inactivate NeXus error messages, as creation may fail */
  ret = NXcompmakedata64(f, part, NX_FLOAT64, detector.rank, fulldims, NX_COMPRESSION, dims);
  if (ret != NX_OK) {
    /* failed: data set already exists */
    int datatype=0;
    int rank=0;
    exists=1;
    /* inquire current size of data set (nb of events stored) */
    NXopendata(f, part);
    NXgetinfo64(f, &rank, current_dims, &datatype);
    NXclosedata(f);
  }
  NXMEnableErrorReporting();  /* re-enable NeXus error messages */

  /* open the data set */
  if (NXopendata(f, part) == NX_ERROR) {
    fprintf(stderr, "Warning: could not open DataSet %s '%s' (NeXus)\n",
      part, detector.title);
    return(NX_ERROR);
  }
  if (strcasestr(detector.format, "list")) {
    current_dims[1] = current_dims[2] = 0; /* set starting location for writing slab */
    NXputslab64(f, data, current_dims, dims);
    if (!exists)
      printf("Events:   \"%s\"\n",
        strlen(detector.filename) ? detector.filename : detector.component);
    else
      printf("Append:   \"%s\"\n",
	     strlen(detector.filename) ? detector.filename : detector.component);
  } else {
    NXputdata (f, data);
  }

  if (strstr(part,"data") || strstr(part, "events")) {
    NXputattr(f, "signal", &signal, 1, NX_INT32);
    nxprintattr(f, "short_name", "%s", strlen(detector.filename) ?
      detector.filename : detector.component);
  }
  nxprintattr(f, "long_name", "%s '%s'", part, detector.title);
  NXclosedata(f);

  return(NX_OK);
} /* mcdetector_out_array_nexus */

/*******************************************************************************
* mcdetector_out_data_nexus: write detector axes+data into current NXdata
*   The data:NXdetector is opened, then filename:NXdata
*   requires: NXentry to be opened
*******************************************************************************/
int mcdetector_out_data_nexus(NXhandle f, MCDETECTOR detector)
{
  char data_name[CHAR_BUF_LENGTH];

  if (!f || !detector.m || mcdisable_output_files) return(NX_OK);

  strcpy_valid(data_name,
    strlen(detector.filename) ?
      detector.filename : detector.component);
  NXlink pLink;
  int    linked = 0;
  /* the NXdetector group has been created in mcinfo_out_nexus (siminfo_init) */
  if (NXopengroup(f, "instrument", "NXinstrument") == NX_OK) {
    if (NXopengroup(f, "components", "NXdata") == NX_OK) {
      if (NXopengroup(f, detector.nexuscomp, "NXdata") == NX_OK) {
	if (NXopengroup(f, "output", "NXdetector") == NX_OK) {

	  /* the NXdata group has been created in mcdatainfo_out_nexus */
	  if (NXopengroup(f, data_name, "NXdata") == NX_OK) {
	    
	    MPI_MASTER(
		       nxprintattr(f, "options", "%s",
				   strlen(detector.options) ? detector.options : "None");
		       );
	    /* write axes, for histogram data sets, not for lists */
	    if (!strcasestr(detector.format, "list")) {
	      mcdetector_out_axis_nexus(f, detector.xlabel, detector.xvar,
					1, detector.m, detector.xmin, detector.xmax);
	      mcdetector_out_axis_nexus(f, detector.ylabel, detector.yvar,
					2, detector.n, detector.ymin, detector.ymax);
	      mcdetector_out_axis_nexus(f, detector.zlabel, detector.zvar,
					3, detector.p, detector.zmin, detector.zmax); 
	    } else {
	      	    MPI_MASTER(
			       nxprintattr(f, "dataset columns", "%s",
					   strlen(detector.ylabel) ? detector.ylabel : "None");
		    );
	    }

	    /* write the actual data (appended if already exists) */
	    if (!strcasestr(detector.format, "list") && !strcasestr(detector.format, "pixels")) {
	      mcdetector_out_array_nexus(f, "data", detector.p1, detector);
	      mcdetector_out_array_nexus(f, "errors", detector.p2, detector);
	      mcdetector_out_array_nexus(f, "ncount", detector.p0, detector);
	    } else if (strcasestr(detector.format, "pixels")) {
	      mcdetector_out_array_nexus(  f, "pixels", detector.p1, detector);
	    } else {
	      mcdetector_out_array_nexus(  f, "events", detector.p1, detector);
	    }
	    linked = NXgetgroupID(f, &pLink) == NX_OK;
	    NXclosegroup(f);
	  } /* NXdata data_name*/
	  NXclosegroup(f);
	} /* NXdetector output */
	NXclosegroup(f);
      } /* NXdata detector.nexuscomp */
      NXclosegroup(f);
    } /* NXdata components */
    NXclosegroup(f);
  } /* NXdata instrument */
  
  if (linked && !strcasestr(detector.format, "pixels")) {
    if (NXopengroup(f, "data", "NXdetector") == NX_OK) {
      NXmakelink(f, &pLink);
      NXclosegroup(f);
    }
  }
  return(NX_OK);
} /* mcdetector_out_array_nexus */


MCDETECTOR mcdetector_out_0D_nexus(MCDETECTOR detector)
{
  /* Write data set information to NeXus file. */
  MPI_MASTER(
    mcdatainfo_out_nexus(nxhandle, detector);
  );

  return(detector);
} /* mcdetector_out_0D_ascii */

MCDETECTOR mcdetector_out_1D_nexus(MCDETECTOR detector)
{
  MPI_MASTER(
  mcdatainfo_out_nexus(nxhandle, detector);
  mcdetector_out_data_nexus(nxhandle, detector);
  );
  return(detector);
} /* mcdetector_out_1D_ascii */

MCDETECTOR mcdetector_out_2D_nexus(MCDETECTOR detector)
{
  MPI_MASTER(
  mcdatainfo_out_nexus(nxhandle, detector);
  mcdetector_out_data_nexus(nxhandle, detector);
  );


  return(detector);
} /* mcdetector_out_2D_nexus */

MCDETECTOR mcdetector_out_3D_nexus(MCDETECTOR detector)
{
  MPI_MASTER(
  mcdatainfo_out_nexus(nxhandle, detector);
  mcdetector_out_data_nexus(nxhandle, detector);
  );
  return(detector);
} /* mcdetector_out_3D_nexus */


#endif /* USE_NEXUS*/








/* ========================================================================== */

/*                            Main input functions                            */
/*            DETECTOR_OUT_xD function calls -> ascii or NeXus                */

/* ========================================================================== */

/*******************************************************************************
* siminfo_init:   open SIM and write header
*******************************************************************************/
FILE *siminfo_init(FILE *f)
{
  int exists=0;

  /* check format */
  if (!mcformat || !strlen(mcformat)
   || !strcasecmp(mcformat, "MCSTAS") || !strcasecmp(mcformat, "MCXTRACE")
   || !strcasecmp(mcformat, "PGPLOT") || !strcasecmp(mcformat, "GNUPLOT") || !strcasecmp(mcformat, "MCCODE")
   || !strcasecmp(mcformat, "MATLAB")) {
    mcformat="McCode";
#ifdef USE_NEXUS
  } else if (strcasestr(mcformat, "NeXus")) {
    mcformat="NeXus";
#endif
  } else {
    fprintf(stderr,
	    "Warning: You have requested the output format %s which is unsupported by this binary. Resetting to standard %s format.\n",mcformat ,"McCode");
    mcformat="McCode";
  }

  /* open the SIM file if not defined yet */
  if (siminfo_file || mcdisable_output_files)
    return (siminfo_file);

#ifdef USE_NEXUS
  /* only master writes NeXus header: calls NXopen(nxhandle) */
  if (mcformat && strcasestr(mcformat, "NeXus")) {
	  MPI_MASTER(
	  siminfo_file = mcnew_file(siminfo_name, "h5", &exists);
    if(!siminfo_file)
      fprintf(stderr,
	      "Warning: could not open simulation description file '%s'\n",
	      siminfo_name);
	  else
	    mcinfo_out_nexus(nxhandle);
	  );
#ifdef USE_MPI
    { /* once per node, at the first call (from mccode_main, on every node): the
         per-node event list files name their data sets after the master's
         NXentry (mclist_node_dset), which a NeXus scan step increments */
      static int sent = 0;
      if (!sent++) MPI_Bcast(mcnxentry, CHAR_BUF_LENGTH, MPI_CHAR, mpi_node_root, MPI_COMM_WORLD);
    }
#endif
    return(siminfo_file); /* points to nxhandle */
  }
#endif

  /* write main description file (only MASTER) */
  MPI_MASTER(

  siminfo_file = mcnew_file(siminfo_name, "sim", &exists);
  if(!siminfo_file)
    fprintf(stderr,
	    "Warning: could not open simulation description file '%s'\n",
	    siminfo_name);
  else
  {
    /* write SIM header */
    time_t t=time(NULL);
    siminfo_out("%s simulation description file for %s.\n",
      MCCODE_NAME, instrument_name);
    siminfo_out("Date:    %s", ctime(&t)); /* includes \n */
    siminfo_out("Program: %s\n\n", MCCODE_STRING);

    siminfo_out("begin instrument: %s\n", instrument_name);
    mcinfo_out(   "  ", siminfo_file);
    siminfo_out("end instrument\n");

    siminfo_out("\nbegin simulation: %s\n", dirname);
    mcruninfo_out("  ", siminfo_file);
    siminfo_out("end simulation\n");

  }
  ); /* MPI_MASTER */
  return (siminfo_file);

} /* siminfo_init */

#if defined(USE_MPI) && defined(USE_NEXUS)
static void mclist_vds_write(void);
#endif

/*******************************************************************************
*   Timing: monotonic wall clock of INITIALIZE, TRACE and FINALLY (master only)
*******************************************************************************/
long long mccode_time_ns(void)
{
#if defined(_WIN32)
  LARGE_INTEGER c, f;
  QueryPerformanceCounter(&c);
  QueryPerformanceFrequency(&f);
  return (c.QuadPart/f.QuadPart)*1000000000LL
       + (c.QuadPart%f.QuadPart)*1000000000LL/f.QuadPart;
#elif defined(__APPLE__)
  // CLOCK_MONOTONIC has only microsecond resolution on macOS
  static mach_timebase_info_data_t tb;
  if (!tb.denom) mach_timebase_info(&tb);
  return (long long)(mach_absolute_time()*tb.numer/tb.denom);
#else
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (long long)ts.tv_sec*1000000000LL + ts.tv_nsec;
#endif
}

// durations in ns, set by mccode_main(); mctime_finally_t0 is 0 unless the normal end was reached
long long mctime_init_ns = 0;
long long mctime_trace_ns = 0;
long long mctime_finally_t0 = 0;

/*******************************************************************************
*   siminfo_close:  close SIM
*******************************************************************************/
void siminfo_close()
{
#ifdef USE_MPI
  if(mpi_node_rank == mpi_node_root) {
#endif
  if(siminfo_file && !mcdisable_output_files) {
    long long tfinally = mctime_finally_t0 ? mccode_time_ns() - mctime_finally_t0 : 0;
#ifdef USE_NEXUS
    if (mcformat && strcasestr(mcformat, "NeXus")) {
      time_t t=time(NULL);
      nxprintf(nxhandle, "end_time", "%s", ctime(&t));
      nxprintf(nxhandle, "duration", "%li", (long)t-mcstartdate);
      if (mctime_finally_t0) {
        nxprintf(nxhandle, "timing_init", "%.2f [s]", mctime_init_ns*1e-9);
        nxprintf(nxhandle, "timing_trace", "%.2f [s]", mctime_trace_ns*1e-9);
        nxprintf(nxhandle, "timing_finally", "%.2f [s]", tfinally*1e-9);
      }
      NXclosegroup(nxhandle); /* NXentry */
      NXclose(&nxhandle);
#ifdef USE_MPI
      mclist_vds_write(); /* event lists from all nodes, needs NXclose */
#endif
    } else {
#endif
      // ponytail: master's values only, no MPI reduction
      if (mctime_finally_t0) {
        siminfo_out("\nbegin timing\n");
        siminfo_out("  Init: %.2f [s]\n", mctime_init_ns*1e-9);
        siminfo_out("  Trace: %.2f [s]\n", mctime_trace_ns*1e-9);
        siminfo_out("  Finally: %.2f [s]\n", tfinally*1e-9);
        siminfo_out("end timing\n");
      }
      fclose(siminfo_file);
#ifdef USE_NEXUS
    }
#endif
#ifdef USE_MPI
  }
#endif
    siminfo_file = NULL;
  }
} /* siminfo_close */

/*******************************************************************************
* mcdetector_write_0D / mcdetector_out_0D: wrapper for 0D (single value).
*   Output single detector/monitor data (p0, p1, p2).
*   Title is t, component name is c. total is as for mcdetector_write_1D.
*******************************************************************************/
static MCDETECTOR mcdetector_write_0D(char *t, double p0, double p1, double p2,
			     char *c, Coords posa, Rotation rota, int index,
                  const double *total)
{
  /* import and perform basic detector analysis (and handle MPI reduce) */
  MCDETECTOR detector = detector_import(mcformat,
    c, (t ? t : MCCODE_STRING " data"),
    1, 1, 1,
    "I", "", "",
    "I", "", "",
    0, 0, 0, 0, 0, 0, c,
    &p0, &p1, &p2, posa, rota, index, total); /* write Detector: line */

#ifdef USE_NEXUS
  if (strcasestr(detector.format, "NeXus"))
    return(mcdetector_out_0D_nexus(detector));
  else
#endif
    return(mcdetector_out_0D_ascii(detector));

} /* mcdetector_write_0D */

MCDETECTOR mcdetector_out_0D(char *t, double p0, double p1, double p2,
			     char *c, Coords posa, Rotation rota, int index)
{
  return(mcdetector_write_0D(t, p0, p1, p2, c, posa, rota, index, NULL));
} /* mcdetector_out_0D */



/*******************************************************************************
* mcdetector_write_1D / mcdetector_out_1D: wrapper for 1D.
*   Output 1d detector data (p0, p1, p2) for n bins linearly
*   distributed across the range x1..x2 (x1 is lower limit of first
*   bin, x2 is upper limit of last bin). Title is t, axis labels are xl
*   and yl. File name is f, component name is c.
*
*   t:    title
*   xl:   x-label
*   yl:   y-label
*   xvar: measured variable length
*   x1:   x axus min
*   x2:   x axis max
*   n:    1d data vector lenght
*   p0:   pntr to start of data block#0
*   p1:   pntr to start of data block#1
*   p2:   pntr to start of data block#2
*   f:    filename
*
*   Not included in the macro, and here forwarded to detector_import:
*   c:    ?
*   posa: ?
*   total: NULL for an intensity (mcdetector_out_1D). For a mean
*          (mcdetector_out_1D_mean): its N, mean and p2 over all bins,
*          used for the header total and Detector: line, and the
*          output is marked "mean: yes".
*******************************************************************************/
static MCDETECTOR mcdetector_write_1D(char *t, char *xl, char *yl,
        char *xvar, double x1, double x2,
        long n,
        double *p0, double *p1, double *p2, char *f,
        char *c, Coords posa, Rotation rota, int index,
                  const double *total)
{
  /* import and perform basic detector analysis (and handle MPI_Reduce) */
  // detector_import calls mcdetector_statistics, which will return different
  // MCDETECTOR versions for 1-D data based on the value of mcformat.
  //
  MCDETECTOR detector = detector_import(mcformat,
    c, (t ? t : MCCODE_STRING " 1D data"),
    n, 1, 1,
    xl, yl, (n > 1 ? "Signal per bin" : " Signal"),
    xvar, "(I,I_err)", "I",
    x1, x2, 0, 0, 0, 0, f,
    p0, p1, p2, posa, rota, index, total); /* write Detector: line */
  if (!detector.p1 || !detector.m) return(detector);

#ifdef USE_NEXUS
  if (strcasestr(detector.format, "NeXus"))
    detector = mcdetector_out_1D_nexus(detector);
  else
#endif
    detector = mcdetector_out_1D_ascii(detector);
  if (detector.p1 != p1 && detector.p1) {
    // mcdetector_statistics allocated memory but it hasn't been freed.
    free(detector.p1);
    // plus undo the other damage done there:
    detector.p0 = p0; // was set to NULL
    detector.p1 = p1; // was set to this_p1
    detector.p2 = p2; // was set to NULL
    detector.m = detector.n; // (e.g., labs(n))
    detector.n = 1;  // not (n x n)
    detector.istransposed = n < 0 ? 1 : 0;
  }
  return detector;

} /* mcdetector_write_1D */

MCDETECTOR mcdetector_out_1D(char *t, char *xl, char *yl,
        char *xvar, double x1, double x2,
        long n,
        double *p0, double *p1, double *p2, char *f,
        char *c, Coords posa, Rotation rota, int index)
{
  return(mcdetector_write_1D(t, xl, yl, xvar, x1, x2, n, p0, p1, p2, f, c, posa, rota, index, NULL));
} /* mcdetector_out_1D */

/*******************************************************************************
* mcdetector_write_2D / mcdetector_out_2D: wrapper for 2D.
*   Special case for list: master creates file first, then slaves append their
*   blocks without header-
*
*   t:    title
*   xl:   x-label
*   yl:   y-label
*   x1:   x axus min
*   x2:   x axis max
*   y1:   y axis min
*   y2:   y axis max
*   m:    dim 1 (x) size
*   n:    dim 2 (y) size
*   p0:   pntr to start of data block#0
*   p1:   pntr to start of data block#1
*   p2:   pntr to start of data block#2
*   f:    filename
*
*   Not included in the macro, and here forwarded to detector_import:
*   c:    ?
*   posa: ?
*   rota: ?
*   total: as for mcdetector_write_1D (mcdetector_out_2D_mean for a mean)
*******************************************************************************/
static MCDETECTOR mcdetector_write_2D(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
		  char *c, Coords posa, Rotation rota, int index,
                  const double *total)
{
  char xvar[CHAR_BUF_LENGTH];
  char yvar[CHAR_BUF_LENGTH];

  /* create short axes labels */
  if (xl && strlen(xl)) { strncpy(xvar, xl, CHAR_BUF_LENGTH); xvar[2]='\0'; }
  else strcpy(xvar, "x");
  if (yl && strlen(yl)) { strncpy(yvar, yl, CHAR_BUF_LENGTH); yvar[2]='\0'; }
  else strcpy(yvar, "y");

  MCDETECTOR detector;

  /* import and perform basic detector analysis (and handle MPI_Reduce) */
  if (labs(m) == 1) {/* n>1 on Y, m==1 on X: 1D, no X axis*/
    detector = detector_import(mcformat,
      c, (t ? t : MCCODE_STRING " 1D data"),
      n, 1, 1,
      yl, "", "Signal per bin",
      yvar, "(I,Ierr)", "I",
      y1, y2, x1, x2, 0, 0, f,
      p0, p1, p2, posa, rota, index, total); /* write Detector: line */
  } else if (labs(n)==1) {/* m>1 on X, n==1 on Y: 1D, no Y axis*/
    detector = detector_import(mcformat,
      c, (t ? t : MCCODE_STRING " 1D data"),
      m, 1, 1,
      xl, "", "Signal per bin",
      xvar, "(I,Ierr)", "I",
      x1, x2, y1, y2, 0, 0, f,
      p0, p1, p2, posa, rota, index, total); /* write Detector: line */
  }else {
    detector = detector_import(mcformat,
      c, (t ? t : MCCODE_STRING " 2D data"),
      m, n, 1,
      xl, yl, "Signal per bin",
      xvar, yvar, "I",
      x1, x2, y1, y2, 0, 0, f,
      p0, p1, p2, posa, rota, index, total); /* write Detector: line */
  }

  if (!detector.p1 || !detector.m) return(detector);

#ifdef USE_NEXUS
  if (strcasestr(detector.format, "NeXus"))
    return(mcdetector_out_2D_nexus(detector));
  else
#endif
    return(mcdetector_out_2D_ascii(detector));

} /* mcdetector_write_2D */

MCDETECTOR mcdetector_out_2D(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
		  char *c, Coords posa, Rotation rota, int index)
{
  return(mcdetector_write_2D(t, xl, yl, x1, x2, y1, y2, m, n, p0, p1, p2, f, c, posa, rota, index, NULL));
} /* mcdetector_out_2D */

/*******************************************************************************
* mcdetector_mean: N, mean and its p2 for n bins, from the sums over events of
*   1, w, w^2, w*v and w*v^2. Returns the 3 arrays in one block, to be freed.
*   The error is sqrt(variance/Neff), with Neff=sum(w)^2/sum(w^2). p2 is such that
*   mcestimate_error returns it, as corrected for N-1 (the mean if N=1).
*   N, mean and p2 over all bins go to total, for the header.
*   MPI: all is on the root, other nodes have 0, for the later sum over nodes.
*******************************************************************************/
static double *mcdetector_mean(long n, double *p0, double *w, double *w2, double *p1, double *p2,
                  double *total)
{
  long    i, j, n1 = n+1;                      /* last one is the sum over bins */
  double *in[5] = {p0, p1, p2, w, w2};
  double *b     = (double *)calloc(5*n1, sizeof(double));
  double *N = b, *P1 = b+n1, *P2 = b+2*n1, *W = b+3*n1, *W2 = b+4*n1;
  if (!b) {
    fprintf(stderr, "Error: Out of memory for %li bins (mcdetector_mean)\n", n);
    exit(-1);
  }
  for (j=0; j<5; j++)
    for (i=0; i<n; i++) {
      b[j*n1+i]  = in[j][i];
      b[j*n1+n] += in[j][i];
    }
#ifdef USE_MPI
  if (mpi_node_count > 1) {
    mc_MPI_Sum(b, 5*n1);
    if (mpi_node_rank != mpi_node_root) memset(b, 0, 5*n1*sizeof(double));
  }
#endif
  for (i=0; i<n1; i++) {
    double mean = W[i] ? P1[i]/W[i] : 0;
    double var  = W[i] ? P2[i]/W[i] - mean*mean : 0;
    P1[i] = mean;
    P2[i] = 0;
    if (W[i] && N[i] > 1)
      P2[i] = (var > 0 ? var*W2[i]/(W[i]*W[i]) : 0) + mean*mean/(N[i]*N[i]);
  }
  for (j=0; j<3; j++) total[j] = b[j*n1+n];
  return(b);
} /* mcdetector_mean */

/*******************************************************************************
* mcdetector_out_0D/1D/2D_mean: as mcdetector_out_0D/1D/2D, for a mean
*******************************************************************************/
static MCDETECTOR mcdetector_mean_end(MCDETECTOR detector, double *b)
{
  free(b);
  detector.p0 = detector.p1 = detector.p2 = NULL;
  return(detector);
} /* mcdetector_mean_end */

MCDETECTOR mcdetector_out_0D_mean(char *t, double p0, double w, double w2, double p1, double p2,
                  char *c, Coords posa, Rotation rota, int index)
{
  double  total[3];
  double *b = mcdetector_mean(1, &p0, &w, &w2, &p1, &p2, total);
  return(mcdetector_mean_end(mcdetector_write_0D(t, b[0], b[2], b[4], c, posa, rota, index, total), b));
} /* mcdetector_out_0D_mean */

MCDETECTOR mcdetector_out_1D_mean(char *t, char *xl, char *yl,
                  char *xvar, double x1, double x2, long n,
                  double *p0, double *w, double *w2, double *p1, double *p2, char *f,
                  char *c, Coords posa, Rotation rota, int index)
{
  long    nb = labs(n), n1 = nb+1;
  double  total[3];
  double *b  = mcdetector_mean(nb, p0, w, w2, p1, p2, total);
  return(mcdetector_mean_end(mcdetector_write_1D(t, xl, yl, xvar, x1, x2, n, b, b+n1, b+2*n1, f,
    c, posa, rota, index, total), b));
} /* mcdetector_out_1D_mean */

MCDETECTOR mcdetector_out_2D_mean(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2, long m, long n,
                  double *p0, double *w, double *w2, double *p1, double *p2, char *f,
                  char *c, Coords posa, Rotation rota, int index)
{
  long    nb = labs(m*n), n1 = nb+1;
  double  total[3];
  double *b  = mcdetector_mean(nb, p0, w, w2, p1, p2, total);
  return(mcdetector_mean_end(mcdetector_write_2D(t, xl, yl, x1, x2, y1, y2, m, n, b, b+n1, b+2*n1, f,
    c, posa, rota, index, total), b));
} /* mcdetector_out_2D_mean */

/*******************************************************************************
* mcdetector_list_import: build the MCDETECTOR structure for a 2D_list call
*   (no MPI communication for event lists, histograms are MPI_Reduce'd as usual)
*******************************************************************************/
static MCDETECTOR mcdetector_list_import(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
                  char *c, Coords posa, Rotation rota, char* options, int index)
{
  char xvar[CHAR_BUF_LENGTH];
  char yvar[CHAR_BUF_LENGTH];
  int  islist = (mcformat && strcasestr(mcformat, "list") != NULL);

  /* create short axes labels */
  if (xl && strlen(xl)) { strncpy(xvar, xl, CHAR_BUF_LENGTH); xvar[2]='\0'; }
  else strcpy(xvar, "x");
  if (yl && strlen(yl)) { strncpy(yvar, yl, CHAR_BUF_LENGTH); yvar[2]='\0'; }
  else strcpy(yvar, "y");

  MCDETECTOR detector;

  /* import and perform basic detector analysis (and handle MPI_Reduce) */
  if (!islist && labs(m) == 1) {/* n>1 on Y, m==1 on X: 1D, no X axis*/
    detector = detector_import(mcformat,
      c, (t ? t : MCCODE_STRING " 1D data"),
      n, 1, 1,
      yl, "", "Signal per bin",
      yvar, "(I,Ierr)", "I",
      y1, y2, x1, x2, 0, 0, f,
      p0, p1, p2, posa, rota, index, NULL); /* write Detector: line */
  } else if (!islist && labs(n)==1) {/* m>1 on X, n==1 on Y: 1D, no Y axis*/
    detector = detector_import(mcformat,
      c, (t ? t : MCCODE_STRING " 1D data"),
      m, 1, 1,
      xl, "", "Signal per bin",
      xvar, "(I,Ierr)", "I",
      x1, x2, y1, y2, 0, 0, f,
      p0, p1, p2, posa, rota, index, NULL); /* write Detector: line */
  }else {
    detector = detector_import(mcformat,
      c, (t ? t : MCCODE_STRING " 2D data"),
      m, n, 1,
      xl, yl, "Signal per bin",
      xvar, yvar, "I",
      x1, x2, y1, y2, 0, 0, f,
     p0, p1, p2, posa, rota, index, NULL); /* write Detector: line */
  }

  if (options && strlen(options)) {
    strncpy(detector.options, options, CHAR_BUF_LENGTH-1);
    detector.options[CHAR_BUF_LENGTH-1] = '\0';
  } else {
    strcpy(detector.options,"None");
  }


  return(detector);
} /* mcdetector_list_import */

/*******************************************************************************
* mcdetector_list_write: write one imported block (local, no MPI communication).
*   append_raw=0: full write (NeXus data info + data, or ASCII header/# Data + rows)
*   append_raw=1: continuation block, rows are appended to the existing data set
*******************************************************************************/
static void mcdetector_list_write(MCDETECTOR detector, int append_raw)
{
  if (!detector.p1 || !detector.m || mcdisable_output_files) return;

#ifdef USE_NEXUS
  if (strcasestr(detector.format, "NeXus")) {
    if (!append_raw) mcdatainfo_out_nexus(nxhandle, detector);
    mcdetector_out_data_nexus(nxhandle, detector);
    return;
  }
#endif
  if (!append_raw) {
    mcdetector_out_2D_ascii(detector);
  } else {
    int   exists  = 0;
    FILE *outfile = mcnew_file(detector.filename, "dat", &exists);
    if (outfile) {
      mcdetector_out_array_ascii(detector.m, detector.n*detector.p, detector.p1,
        outfile, detector.istransposed);
      fclose(outfile);
    }
  }
} /* mcdetector_list_write */

#ifdef USE_MPI
/*******************************************************************************
* MPI event-list output
*
*   Event lists are concatenated on the master node, which is the only writer.
*
*   During the final save (mcsave_final=1, set by mccode_main before finally())
*   every node executes the same SAVE sequence, so the exchange is collective:
*   the number of blocks per node is gathered first, hence nodes without any
*   event still take part, and the master receives exactly what is announced.
*
*   Any other call (a list buffer flushed during TRACE, e.g. Monitor_nD
*   'list all', or a signal-triggered save) happens at a different time on each
*   node and must not communicate: the master writes its block directly, the
*   other nodes append theirs to a local spool file which is sent to the master
*   during the final save and then removed.
*
*   NeXus is different: event lists are neither sent nor copied. Every node,
*   the master included, appends its blocks to its own HDF5 file
*   dirname/mccode_node<rank>.h5 (compressed as set by NX_COMPRESSION). The final save only
*   gathers the row counts, and the master writes the 'events' data set of
*   mccode.h5 as an HDF5 virtual data set (VDS) concatenating the nodes in rank
*   order (see mclist_vds_write). The mccode_node*.h5 files are part of the
*   result; 'h5repack -l CONTI' makes a self-contained copy.
*******************************************************************************/
#ifdef USE_NEXUS
/* one VDS to create in mccode.h5 after NXclose (master only) */
struct mclist_vds {
  char       path[4*CHAR_BUF_LENGTH]; /* /entry/.../events in mccode.h5 */
  char       dset[2*CHAR_BUF_LENGTH]; /* data set in the mccode_node*.h5 files */
  char       short_name[CHAR_BUF_LENGTH];
  char       long_name[2*CHAR_BUF_LENGTH];
  long long  cols;
  long long *rows;                    /* per node */
  struct mclist_vds *next;
};
static struct mclist_vds *mclist_vds_list = NULL;
static int mclist_node_file_created = 0;

/* name of the event data set of a list monitor in the per-node files */
static void mclist_node_dset(char *dset, char *f, char *c, int index)
{
  char valid[CHAR_BUF_LENGTH+1];
  if (!strcpy_valid(valid, (f && strlen(f)) ? f : c)) strcpy(valid, "list");
  /* prefixed by the NXentry: the steps of a NeXus scan share the per-node files */
  snprintf(dset, 2*CHAR_BUF_LENGTH, "%s_list%d_%s", mcnxentry, index, valid);
}

/* string attribute on an HDF5 object */
static void mclist_vds_attr(hid_t obj, char *name, char *value)
{
  hid_t type  = H5Tcopy(H5T_C_S1);
  hid_t space = H5Screate(H5S_SCALAR);
  hid_t attr;
  H5Tset_size(type, strlen(value) ? strlen(value) : 1);
  attr = H5Acreate2(obj, name, type, space, H5P_DEFAULT, H5P_DEFAULT);
  if (attr >= 0) { H5Awrite(attr, type, value); H5Aclose(attr); }
  H5Sclose(space);
  H5Tclose(type);
}

/* append rows*cols values to data set dset of this node's file (created,
   truncated, on the first append of a run writing entry1; reopened by the
   later steps of a NeXus scan). nxpath is where the events go in mccode.h5,
   below the NXentry (stored with the entry as attributes 'mccode_path' and
   'mccode_entry', for nexus_vds.py). Returns the number of rows now in the
   data set (0 if none), or -1 on error. No MPI communication. */
static long long mclist_node_append(char *dset, char *nxpath, long long rows, long long cols, double *data)
{
  char      name[CHAR_BUF_LENGTH];
  char     *file;
  hid_t     fid, did = -1, space;
  hsize_t   dims[2] = {0, 0};
  long long total = -1;
  /* a new mccode.h5 starts afresh; a later NXentry is a NeXus scan step whose
     predecessors' events are in the same per-node file */
  int       fresh = !strcmp(mcnxentry, "entry1");

  snprintf(name, sizeof(name), "mccode_node%d", mpi_node_rank);
  if (!rows && !mclist_node_file_created) {
    /* nothing yet: only make sure no file of an earlier run is left over */
    static int checked = 0;
    if (!checked && fresh) { file = mcfull_file(name, "h5"); remove(file); free(file); }
    checked = 1;
    return(0);
  }

  file = mcfull_file(name, "h5");
  if (!mclist_node_file_created) {
    FILE *prev = fresh ? NULL : fopen(file, "rb");
    if (prev) { fclose(prev); fid = H5Fopen(file, H5F_ACC_RDWR, H5P_DEFAULT); }
    else        fid = H5Fcreate(file, H5F_ACC_TRUNC, H5P_DEFAULT, H5P_DEFAULT);
    if (fid >= 0) mclist_node_file_created = 1;
  } else
    fid = H5Fopen(file, H5F_ACC_RDWR, H5P_DEFAULT);
  if (fid < 0) {
    fprintf(stderr, "Error: [MPI node %i] could not open '%s' to store %lli events (mclist_node_append)\n",
      mpi_node_rank, file, rows);
    free(file);
    return(-1);
  }

  if (H5Lexists(fid, dset, H5P_DEFAULT) > 0) {
    did = H5Dopen2(fid, dset, H5P_DEFAULT);
    if (did >= 0) {
      space = H5Dget_space(did);
      H5Sget_simple_extent_dims(space, dims, NULL);
      H5Sclose(space);
    }
  } else if (rows && cols) {
    /* 2D, chunked (~1 MB), unlimited along events, deflate as NX_COMPRESSION */
    hsize_t maxdims[2] = {H5S_UNLIMITED, cols};
    hsize_t chunk[2]   = {cols < 131072 ? 131072/cols : 1, cols};
    hid_t   plist      = H5Pcreate(H5P_DATASET_CREATE);
    dims[1] = cols;
    space   = H5Screate_simple(2, dims, maxdims);
    H5Pset_chunk(plist, 2, chunk);
    int     level      = NX_COMPRESSION == NX_COMP_LZW ? 6 /* NAPI default */
                       : NX_COMPRESSION/100 == NX_COMP_LZW ? NX_COMPRESSION%100 : -1;
    if (level >= 0 && H5Zfilter_avail(H5Z_FILTER_DEFLATE) > 0) {
      H5Pset_shuffle(plist);
      H5Pset_deflate(plist, level);
    }
    did = H5Dcreate2(fid, dset, H5T_NATIVE_DOUBLE, space, H5P_DEFAULT, plist, H5P_DEFAULT);
    if (did >= 0) {
      mclist_vds_attr(did, "mccode_path",  nxpath);
      mclist_vds_attr(did, "mccode_entry", mcnxentry);
    }
    H5Sclose(space);
    H5Pclose(plist);
  } else { /* no data set and nothing to add */
    H5Fclose(fid);
    free(file);
    return(0);
  }

  if (did >= 0) {
    total = (long long)dims[0];
    if (rows && dims[1] != (hsize_t)cols)
      fprintf(stderr, "Error: [MPI node %i] %lli events of %lli columns can not be appended to %llu columns in '%s' (mclist_node_append)\n",
        mpi_node_rank, rows, cols, (unsigned long long)dims[1], file);
    else if (rows) {
      hsize_t start[2] = {dims[0], 0}, count[2] = {rows, cols};
      hid_t   mspace   = H5Screate_simple(2, count, NULL);
      dims[0] += rows;
      if (H5Dset_extent(did, dims) >= 0
       && (space = H5Dget_space(did)) >= 0) {
        H5Sselect_hyperslab(space, H5S_SELECT_SET, start, NULL, count, NULL);
        if (H5Dwrite(did, H5T_NATIVE_DOUBLE, mspace, space, H5P_DEFAULT, data) >= 0)
          total = (long long)dims[0];
        H5Sclose(space);
      }
      H5Sclose(mspace);
      if (total != (long long)dims[0])
        fprintf(stderr, "Error: [MPI node %i] could not write %lli events to '%s' (mclist_node_append)\n",
          mpi_node_rank, rows, file);
    }
    H5Dclose(did);
  }
  H5Fflush(fid, H5F_SCOPE_LOCAL);
  H5Fclose(fid);
  free(file);
  return(total);
} /* mclist_node_append */

/* master, on a terminating signal: an interrupted run makes no collective call,
   so event lists stay in the per-node files without VDS in mccode.h5 */
static void mclist_interrupt_note(void)
{
  char *dir = dirname && strlen(dirname) ? dirname : ".";
  if (mpi_node_count < 2 || mpi_node_rank != mpi_node_root
   || !mcformat || !strcasestr(mcformat, "NeXus") || mcdisable_output_files) return;
  fprintf(stderr, "Warning: interrupted MPI run: event lists (if any) stay in %s%smccode_node*.h5, not linked from mccode.h5. "
    "Link them with: python3 \"$(%s --showcfg=tooldir)/Python/mccodelib/nexus_vds.py\" %s\n",
    dir, MC_PATHSEP_S, strcmp(MCCODE_NAME, "mcxtrace") ? "mcrun" : "mxrun", dir);
}

/* master, after NXclose: create the VDS registered by mcdetector_out_list_nexus_mpi */
static void mclist_vds_write(void)
{
  char  *file;
  hid_t  fid;
  if (!mclist_vds_list) return;

  file = mcfull_file(siminfo_name, "h5");
  fid  = H5Fopen(file, H5F_ACC_RDWR, H5P_DEFAULT);
  if (fid < 0)
    fprintf(stderr, "Error: could not reopen '%s' to add event lists (mclist_vds_write)\n", file);

  while (mclist_vds_list) {
    struct mclist_vds *v = mclist_vds_list;
    if (fid >= 0) {
      long long total = 0;
      hsize_t   off = 0, vdims[2];
      hid_t     vspace, plist, did;
      int       node_i, signal = 1;
      for (node_i = 0; node_i < mpi_node_count; node_i++) total += v->rows[node_i];
      vdims[0] = total; vdims[1] = v->cols;
      vspace = H5Screate_simple(2, vdims, NULL);
      plist  = H5Pcreate(H5P_DATASET_CREATE);
      /* nodes in rank order, empty nodes left out. Relative source file names:
         resolved from the directory of mccode.h5 */
      for (node_i = 0; node_i < mpi_node_count; node_i++) {
        char    src[CHAR_BUF_LENGTH];
        hsize_t start[2] = {off, 0}, count[2] = {v->rows[node_i], v->cols};
        hid_t   sspace;
        if (!v->rows[node_i]) continue;
        sspace = H5Screate_simple(2, count, NULL);
        H5Sselect_hyperslab(vspace, H5S_SELECT_SET, start, NULL, count, NULL);
        snprintf(src, sizeof(src), "mccode_node%d.h5", node_i);
        H5Pset_virtual(plist, vspace, src, v->dset, sspace);
        H5Sclose(sspace);
        off += v->rows[node_i];
      }
      H5Sselect_all(vspace);
      did = H5Dcreate2(fid, v->path, H5T_NATIVE_DOUBLE, vspace, H5P_DEFAULT, plist, H5P_DEFAULT);
      if (did >= 0) {
        hid_t ascalar = H5Screate(H5S_SCALAR);
        hid_t attr    = H5Acreate2(did, "signal", H5T_NATIVE_INT, ascalar, H5P_DEFAULT, H5P_DEFAULT);
        if (attr >= 0) { H5Awrite(attr, H5T_NATIVE_INT, &signal); H5Aclose(attr); }
        H5Sclose(ascalar);
        mclist_vds_attr(did, "short_name", v->short_name);
        mclist_vds_attr(did, "long_name",  v->long_name);
        H5Dclose(did);
        printf("Events:   \"%s\" (%lli events from %i nodes, in mccode_node*.h5)\n",
          v->short_name, total, mpi_node_count);
      } else
        fprintf(stderr, "Error: could not create event list '%s' in '%s' (mclist_vds_write)\n", v->path, file);
      H5Pclose(plist);
      H5Sclose(vspace);
    }
    mclist_vds_list = v->next;
    free(v->rows);
    free(v);
  }
  if (fid >= 0) {
    H5Fclose(fid);
    printf("\nNOTE: event lists in %s.h5 (master file) link to mccode_node*.h5.\n"
      "      * Keep all files together; copy or transfer them as a set.\n"
      "      * To merge into one self-contained file, run:\n\n"
      "        h5repack -l CONTI %s.h5 flat.h5\n\n",
      siminfo_name, siminfo_name);
  }
  free(file);
} /* mclist_vds_write */

static MCDETECTOR mcdetector_out_list_nexus_mpi(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
                  char *c, Coords posa, Rotation rota, char* options, int index,
                  MCDETECTOR detector)
{
  long long rows = p1 ? labs(m) : 0;
  long long cols = labs(n);
  long long total, mine[2];
  long long *counts = NULL;
  char      dset[2*CHAR_BUF_LENGTH];
  char      nxpath[4*CHAR_BUF_LENGTH] = "";

  mclist_node_dset(dset, f, c, index);
  if (rows && cols) { /* detector is valid: where the events go in mccode.h5 */
    char data_name[CHAR_BUF_LENGTH];
    strcpy_valid(data_name, strlen(detector.filename) ? detector.filename : detector.component);
    snprintf(nxpath, sizeof(nxpath), "instrument/components/%s/output/%s/events",
      detector.nexuscomp, data_name);
  }
  total = mclist_node_append(dset, nxpath, rows && cols ? rows : 0, cols, p1);
  if (!mcsave_final) return(detector);

  /* final save: collective, only the row counts are sent */
  mine[0] = total > 0 ? total : 0;
  mine[1] = total > 0 ? cols  : 0;
  if (mpi_node_rank == mpi_node_root) {
    counts = (long long *)calloc(2*mpi_node_count, sizeof(long long));
    if (!counts) {
      fprintf(stderr, "Error: Out of memory gathering list sizes (mcdetector_out_list_nexus_mpi)\n");
      exit(-1);
    }
  }
  MPI_Gather(mine, 2, MPI_LONG_LONG, counts, 2, MPI_LONG_LONG,
    mpi_node_root, MPI_COMM_WORLD);

  if (mpi_node_rank == mpi_node_root) {
    long long all = 0, allcols = 0;
    int node_i;
    for (node_i = 0; node_i < mpi_node_count; node_i++) {
      if (!counts[2*node_i]) continue;
      if (!allcols) allcols = counts[2*node_i+1];
      if (counts[2*node_i+1] != allcols) {
        fprintf(stderr, "Warning: MPI node %i has %lli columns for %s, expected %lli. Its %lli events are left out.\n",
          node_i, counts[2*node_i+1], c, allcols, counts[2*node_i]);
        counts[2*node_i] = 0;
      }
      all += counts[2*node_i];
    }
    if (all) {
      /* data set info (attributes) for all events; the data set itself is
         a VDS written by mclist_vds_write after NXclose */
      double dummy = 0;
      char   data_name[CHAR_BUF_LENGTH];
      struct mclist_vds *v = (struct mclist_vds *)calloc(1, sizeof(struct mclist_vds));
      MCDETECTOR info = mcdetector_list_import(t, xl, yl, x1, x2, y1, y2, (long)all, (long)allcols,
        NULL, &dummy, NULL, f, c, posa, rota, options, index);
      info.p1 = NULL; /* attributes and links only */
      mcdatainfo_out_nexus(nxhandle, info);
      mcdetector_out_data_nexus(nxhandle, info);
      if (!v || !(v->rows = (long long *)calloc(mpi_node_count, sizeof(long long))))
        exit(-fprintf(stderr, "Error: Out of memory (mcdetector_out_list_nexus_mpi)\n"));
      strcpy_valid(data_name, strlen(info.filename) ? info.filename : info.component);
      snprintf(v->path, sizeof(v->path), "/%s/instrument/components/%s/output/%s/events",
        mcnxentry, info.nexuscomp, data_name);
      strcpy(v->dset, dset);
      snprintf(v->short_name, sizeof(v->short_name), "%s",
        strlen(info.filename) ? info.filename : info.component);
      snprintf(v->long_name, sizeof(v->long_name), "events '%s'", info.title);
      v->cols = allcols;
      for (node_i = 0; node_i < mpi_node_count; node_i++) v->rows[node_i] = counts[2*node_i];
      v->next = mclist_vds_list;
      mclist_vds_list = v;
    }
    free(counts);
  }
  return(detector);
} /* mcdetector_out_list_nexus_mpi */
#endif /* USE_NEXUS */

static char *mclist_spool_name(char *f, char *c, int index, int node)
{
  char valid[CHAR_BUF_LENGTH+1];
  char name[2*CHAR_BUF_LENGTH];

  if (!strcpy_valid(valid, (f && strlen(f)) ? f : c)) strcpy(valid, "list");
  snprintf(name, sizeof(name), "mcspool_%d_%s_node%d", index, valid, node);
  return(mcfull_file(name, "tmp")); /* dirname/name.tmp, to be freed */
}

/* number of complete blocks in a spool file; the file is rewound.
   Sequential reads only (no fseek/ftell), so spool files may exceed 2 GB. */
static long long mclist_spool_blocks(FILE *sp)
{
  long long blocks = 0, hdr[2];
  double    scratch[4096];
  if (!sp) return(0);
  while (fread(hdr, sizeof(hdr), 1, sp) == 1) {
    long long count = llabs(hdr[0])*llabs(hdr[1]);
    while (count > 0) {
      size_t chunk = count > 4096 ? 4096 : (size_t)count;
      if (fread(scratch, sizeof(double), chunk, sp) != chunk) break;
      count -= chunk;
    }
    if (count) break; /* incomplete last block: ignored */
    blocks++;
  }
  if (fseek(sp, 0, SEEK_SET)) { /* rewind() can not report failure */
    fprintf(stderr, "Error: [MPI node %i] could not rewind spool file (mclist_spool_blocks)\n", mpi_node_rank);
    MPI_Abort(MPI_COMM_WORLD, 1);
    exit(-1);
  }
  return(blocks);
}

static MCDETECTOR mcdetector_out_list_mpi(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
                  char *c, Coords posa, Rotation rota, char* options, int index)
{
  long long rows = p1 ? labs(m) : 0;
  long long cols = labs(n);
  MCDETECTOR detector;

  /* local block: no MPI communication is done for lists in detector_import */
  detector = mcdetector_list_import(t, xl, yl, x1, x2, y1, y2, m, n,
    p0, p1, p2, f, c, posa, rota, options, index);

  if (mcdisable_output_files) return(detector);

#ifdef USE_NEXUS
  if (mcformat && strcasestr(mcformat, "NeXus"))
    return(mcdetector_out_list_nexus_mpi(t, xl, yl, x1, x2, y1, y2, m, n,
      p0, p1, p2, f, c, posa, rota, options, index, detector));
#endif

  if (!mcsave_final) {
    /* nodes are not synchronised: write (master) or spool (others) locally */
    if (mpi_node_rank == mpi_node_root)
      mcdetector_list_write(detector, 0);
    else if (rows && cols) {
      char *spool = mclist_spool_name(f, c, index, mpi_node_rank);
      FILE *sp    = spool ? fopen(spool, "ab") : NULL;
      long long hdr[2] = { m, n };
      if (!sp
       || fwrite(hdr, sizeof(hdr), 1, sp) != 1
       || fwrite(p1, sizeof(double), rows*cols, sp) != (size_t)(rows*cols))
        fprintf(stderr, "Warning: [MPI node %i] could not spool %lli events of %s to '%s' (mcdetector_out_list_mpi)\n",
          mpi_node_rank, rows, c, spool ? spool : "(null)");
      if (sp) fclose(sp);
      free(spool);
    }
    return(detector);
  }

  /* final save: collective, every node takes part whatever its number of events */
  long long  nblocks = 0, spooled = 0;
  long long *blocks  = NULL;
  char      *spool   = NULL;
  FILE      *sp      = NULL;
  int        master  = (mpi_node_rank == mpi_node_root);

  if (!master) {
    spool = mclist_spool_name(f, c, index, mpi_node_rank);
    if (spool) sp = fopen(spool, "rb");
    spooled = mclist_spool_blocks(sp);
    nblocks = spooled + (rows && cols ? 1 : 0);
  } else {
    blocks = (long long *)calloc(mpi_node_count, sizeof(long long));
    if (!blocks) {
      fprintf(stderr, "Error: Out of memory gathering list sizes (mcdetector_out_list_mpi)\n");
      exit(-1);
    }
  }

  MPI_Gather(&nblocks, 1, MPI_LONG_LONG, blocks, 1, MPI_LONG_LONG,
    mpi_node_root, MPI_COMM_WORLD);

  if (!master) {
    /* send spooled blocks, then the current one */
    long long hdr[2], sent = 0;
    while (sent < nblocks) {
      double *buf = NULL;
      long long count;
      if (sent < spooled) {
        count = 0;
        buf   = NULL;
        if (sp && fread(hdr, sizeof(hdr), 1, sp) == 1) {
          count = llabs(hdr[0])*llabs(hdr[1]);
          buf   = (double *)malloc(count*sizeof(double));
        }
        if (!buf || fread(buf, sizeof(double), count, sp) != (size_t)count) {
          fprintf(stderr, "Error: [MPI node %i] could not read spooled events from '%s' (mcdetector_out_list_mpi)\n",
            mpi_node_rank, spool);
          MPI_Abort(MPI_COMM_WORLD, 1);
          exit(-1); /* not reached: tells the analyzer this path ends */
        }
      } else { /* spool exhausted: current block */
        hdr[0] = m; hdr[1] = n; count = rows*cols;
        buf = p1;
      }
      mc_MPI_Send(hdr, 2, MPI_LONG_LONG, mpi_node_root);
      mc_MPI_Send(buf, count, MPI_DOUBLE, mpi_node_root);
      if (buf != p1) free(buf);
      sent++;
    }
    if (sp) fclose(sp);
    if (spool) { remove(spool); free(spool); }
  } else {
    /* master: own block first, then the other nodes in rank order */
    int written = 0;
    int node_i;
    if (rows && cols && detector.m) { mcdetector_list_write(detector, 0); written = 1; }
    for (node_i = 0; node_i < mpi_node_count; node_i++) {
      long long k;
      if (node_i == mpi_node_root) continue;
      for (k = 0; k < blocks[node_i]; k++) {
        long long hdr[2] = {0, 0};
        long long count;
        double   *buf;
        MCDETECTOR block;
        if (mc_MPI_Recv(hdr, 2, MPI_LONG_LONG, node_i) != MPI_SUCCESS) {
          fprintf(stderr, "Error: MPI master could not receive event list header from node %i (mcdetector_out_list_mpi)\n", node_i);
          MPI_Abort(MPI_COMM_WORLD, 1);
        }
        count = llabs(hdr[0])*llabs(hdr[1]);
        buf   = (double *)malloc((count ? count : 1)*sizeof(double));
        if (!buf || mc_MPI_Recv(buf, count, MPI_DOUBLE, node_i) != MPI_SUCCESS) {
          fprintf(stderr, "Error: MPI master could not receive %lli event list values from node %i (mcdetector_out_list_mpi)\n", count, node_i);
          MPI_Abort(MPI_COMM_WORLD, 1);
        }
        if (llabs(hdr[1]) != cols)
          fprintf(stderr, "Warning: MPI node %i sent %lli columns for %s, master has %lli. Appending anyway.\n",
            node_i, llabs(hdr[1]), c, cols);
        if (count) {
          block = mcdetector_list_import(t, xl, yl, x1, x2, y1, y2, (long)hdr[0], (long)hdr[1],
            NULL, buf, NULL, f, c, posa, rota, options, index);
          mcdetector_list_write(block, written);
          written = 1;
        }
        free(buf);
      }
    }
    free(blocks);
  }
  return(detector);
} /* mcdetector_out_list_mpi */
#endif /* USE_MPI */

/*******************************************************************************
* mcdetector_out_2D_list: List mode 2D including forwarding "options" from
* Monitor_nD
*
*   With MPI, event lists from all nodes are written by the master, see
*   mcdetector_out_list_mpi.
*
*   t:    title
*   xl:   x-label
*   yl:   y-label
*   x1:   x axus min
*   x2:   x axis max
*   y1:   y axis min
*   y2:   y axis max
*   m:    dim 1 (x) size
*   n:    dim 2 (y) size
*   p0:   pntr to start of data block#0
*   p1:   pntr to start of data block#1
*   p2:   pntr to start of data block#2
*   f:    filename
*
*   Not included in the macro, and here forwarded to detector_import:
*   c:    ?
*   posa: ?
*   rota: ?
*******************************************************************************/
static MCDETECTOR mcdetector_out_2D_list_write(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
		  char *c, Coords posa, Rotation rota, char* options, int index)
{
  MCDETECTOR detector;

#ifdef USE_MPI
  /* event lists: all nodes must take part, also those without events */
  if (mpi_node_count > 1 && mcformat && strcasestr(mcformat, "list"))
    return(mcdetector_out_list_mpi(t, xl, yl, x1, x2, y1, y2, m, n,
      p0, p1, p2, f, c, posa, rota, options, index));
#endif

  detector = mcdetector_list_import(t, xl, yl, x1, x2, y1, y2, m, n,
    p0, p1, p2, f, c, posa, rota, options, index);

  if (!detector.p1 || !detector.m) return(detector);

#ifdef USE_NEXUS
  if (strcasestr(detector.format, "NeXus"))
    return(mcdetector_out_2D_nexus(detector));
  else
#endif
    return(mcdetector_out_2D_ascii(detector));

} /* mcdetector_out_2D_list_write */

#ifndef NOSIGNALS
/* end of an event list write: handle a signal that came during it. Called
   with the global mcformat as the caller found it (see mcdetector_out_list):
   the replayed save must not see a temporary list format, or it would skip
   the MPI reductions of all histograms while other nodes do them (hang). */
static void mcsig_end_write(double *p1)
{
  mcsig_busy--;
  if (!mcsig_busy && mcsig_pending) {
    int sig = mcsig_pending;
    mcsig_pending = 0;
    mcsig_skip_p1 = p1; /* the block just written */
    mcsig_replay  = 1;
    sighandler(sig);    /* returns only for save/status signals */
    mcsig_replay  = 0;
    mcsig_skip_p1 = NULL;
  }
}
#endif

MCDETECTOR mcdetector_out_2D_list(char *t, char *xl, char *yl,
                  double x1, double x2, double y1, double y2,
                  long m, long n,
                  double *p0, double *p1, double *p2, char *f,
		  char *c, Coords posa, Rotation rota, char* options, int index)
{
  MCDETECTOR detector;
#ifndef NOSIGNALS
  /* the replayed save must not write the block of the interrupted flush again
     (the component resets its buffer only after this call returns) */
  if (mcsig_skip_p1 && p1 == mcsig_skip_p1)
    return(mcdetector_list_import(t, xl, yl, x1, x2, y1, y2, m, n,
      p0, p1, p2, f, c, posa, rota, options, index));
  mcsig_busy++;
#endif
  detector = mcdetector_out_2D_list_write(t, xl, yl, x1, x2, y1, y2, m, n,
    p0, p1, p2, f, c, posa, rota, options, index);
#ifndef NOSIGNALS
  mcsig_end_write(p1);
#endif
  return(detector);
} /* mcdetector_out_2D_list */

/*******************************************************************************
* mcdetector_out_list: wrapper for list output (calls out_2D with mcformat+"list").
*   m=number of events, n=size of each event, N=events received (more than m if truncated)
*******************************************************************************/
MCDETECTOR mcdetector_out_list(char *t, char *xl, char *yl,
                  long m, long n, double N,
                  double *p1, char *f,
			       char *c, Coords posa, Rotation rota, char* options, int index)
{
  char       format_new[CHAR_BUF_LENGTH];
  char      *format_org;
  MCDETECTOR detector;

#ifndef NOSIGNALS
  mcsig_busy++; /* a signal during the write is handled once mcformat is restored */
#endif
  format_org = mcformat;
  strcpy(format_new, mcformat);
  strcat(format_new, " list");
  mcformat = format_new;
#ifdef USE_MPI
  if (mcsave_final && mpi_node_count > 1) mc_MPI_Sum(&N, 1);
#endif
  detector = mcdetector_out_2D_list(t, xl, yl,
                  1,labs(m),1,labs(n),
                  m,n,
                  &N, p1, NULL, f,
		  c, posa,rota,options, index);

  mcformat = format_org;
#ifndef NOSIGNALS
  mcsig_end_write(p1);
#endif
  return(detector);
}

/*******************************************************************************
 * mcuse_dir: set data/sim storage directory and create it,
 * or exit with error if exists
 ******************************************************************************/
static void
mcuse_dir(char *dir)
{
  if (!dir || !strlen(dir)) return;
#ifdef MC_PORTABLE
  fprintf(stderr, "Error: "
          "Directory output cannot be used with portable simulation (mcuse_dir)\n");
  exit(1);
#else  /* !MC_PORTABLE */
  /* handle file://directory URL type */
  if (strncmp(dir, "file://", strlen("file://")))
    dirname = dir;
  else
    dirname = dir+strlen("file://");


#ifdef USE_MPI
  if(mpi_node_rank == mpi_node_root) {
#endif
    int exists=0;
    DIR* handle = opendir(dirname);
    if (handle) {
      /* Directory exists. */
      closedir(handle);
      exists=1;
    }
    if(mkdir(dirname, 0777)) {
#ifndef DANSE
      if(!mcappend) {
	fprintf(stderr, "Error: unable to create directory '%s' (mcuse_dir)\n", dir);
	fprintf(stderr, "(Maybe the directory already exists?)\n");
#endif
#ifdef USE_MPI
	MPI_Abort(MPI_COMM_WORLD, -1);
#endif
	exit(-1);
      }
    }
#ifdef USE_MPI
    }
#endif

  /* remove trailing PATHSEP (if any) */
  while (strlen(dirname) && dirname[strlen(dirname) - 1] == MC_PATHSEP_C)
    dirname[strlen(dirname) - 1]='\0';
#endif /* !MC_PORTABLE */
} /* mcuse_dir */

/*******************************************************************************
* mcinfo: display instrument simulation info to stdout and exit
*******************************************************************************/
static void
mcinfo(void)
{
  fprintf(stdout, "begin instrument: %s\n", instrument_name);
  mcinfo_out("  ", stdout);
  fprintf(stdout, "end instrument\n");
  fprintf(stdout, "begin simulation: %s\n", dirname ? dirname : ".");
  mcruninfo_out("  ", stdout);
  fprintf(stdout, "end simulation\n");
  exit(0); /* includes MPI_Finalize in MPI mode */
} /* mcinfo */

/*******************************************************************************
* mcparameterinfo: display instrument parameter info to stdout and exit
*******************************************************************************/
static void
mcparameterinfo(void)
{
  mcparameterinfo_out("  ", stdout);
  exit(0); /* includes MPI_Finalize in MPI mode */
} /* mcparameterinfo */



#endif /* ndef MCCODE_R_IO_C */

/* end of the I/O section =================================================== */







/*******************************************************************************
* mcset_ncount: set total number of rays to generate
*******************************************************************************/
void mcset_ncount(unsigned long long int count)
{
  mcncount = count;
}

/* mcget_ncount: get total number of rays to generate */
unsigned long long int mcget_ncount(void)
{
  return mcncount;
}

/* mcget_run_num: get curent number of rays */
/* Within the TRACE scope we are now using _particle->uid directly */
unsigned long long int mcget_run_num() // shuld be (_class_particle* _particle) somehow
{
  /* This function only remains for the few cases outside TRACE where we need to know
     the number of simulated particles */
  return mcrun_num;
}

/* mcsetn_arg: get ncount from a string argument */
static void
mcsetn_arg(char *arg)
{
  mcset_ncount((long long int) strtod(arg, NULL));
}

/* mcsetseed: set the random generator seed from a string argument */
static void
mcsetseed(char *arg)
{
  mcseed = atol(arg);
  if(!mcseed) {
  //  srandom(mcseed);
  //} else {
    fprintf(stderr, "Error: seed must not be zero (mcsetseed)\n");
    exit(1);
  }
}

/* Following part is only embedded when not redundent with mccode-r.h ========= */

#ifndef MCCODE_H

/* SECTION: MCDISPLAY support. =============================================== */

/*******************************************************************************
* Just output MCDISPLAY keywords to be caught by an external plotter client.
*******************************************************************************/

void mcdis_magnify(char *what){
  // Do nothing here, better use interactive zoom from the tools
}

/* Set pen colour for the following draw calls of this component, "#rrggbb" or "rrggbb".
   Emitted as integer RGB; backends without support ignore it. */
void mcdis_pencolor(char *hex){
  unsigned int r, g, b;
  if (hex && hex[0] == '#') hex++;
  if (!hex || strlen(hex) != 6 || sscanf(hex, "%2x%2x%2x", &r, &g, &b) != 3) {
    fprintf(stderr, "Warning: mcdis_pencolor: ignoring invalid colour '%s', expected \"#rrggbb\"\n", hex ? hex : "(null)");
    return;
  }
  printf("MCDISPLAY: pencolor(%u,%u,%u)\n", r, g, b);
}

void mcdis_line(double x1, double y1, double z1,
                double x2, double y2, double z2){
  printf("MCDISPLAY: multiline(2,%g,%g,%g,%g,%g,%g)\n",
         x1,y1,z1,x2,y2,z2);
}

void mcdis_dashed_line(double x1, double y1, double z1,
		       double x2, double y2, double z2, int n){
  int i;
  const double dx = (x2-x1)/(2*n+1);
  const double dy = (y2-y1)/(2*n+1);
  const double dz = (z2-z1)/(2*n+1);

  for(i = 0; i < n+1; i++)
    mcdis_line(x1 + 2*i*dx,     y1 + 2*i*dy,     z1 + 2*i*dz,
	       x1 + (2*i+1)*dx, y1 + (2*i+1)*dy, z1 + (2*i+1)*dz);
}

void mcdis_multiline(int count, ...){
  va_list ap;
  double x,y,z;

  printf("MCDISPLAY: multiline(%d", count);
  va_start(ap, count);
  while(count--)
    {
    x = va_arg(ap, double);
    y = va_arg(ap, double);
    z = va_arg(ap, double);
    printf(",%g,%g,%g", x, y, z);
    }
  va_end(ap);
  printf(")\n");
}

void mcdis_rectangle(char* plane, double x, double y, double z,
		     double width, double height){
  /* draws a rectangle in the plane           */
  /* x is ALWAYS width and y is ALWAYS height */
  if (strcmp("xy", plane)==0) {
    mcdis_multiline(5,
		    x - width/2, y - height/2, z,
		    x + width/2, y - height/2, z,
		    x + width/2, y + height/2, z,
		    x - width/2, y + height/2, z,
		    x - width/2, y - height/2, z);
  } else if (strcmp("xz", plane)==0) {
    mcdis_multiline(5,
		    x - width/2, y, z - height/2,
		    x + width/2, y, z - height/2,
		    x + width/2, y, z + height/2,
		    x - width/2, y, z + height/2,
		    x - width/2, y, z - height/2);
  } else if (strcmp("yz", plane)==0) {
    mcdis_multiline(5,
		    x, y - height/2, z - width/2,
		    x, y - height/2, z + width/2,
		    x, y + height/2, z + width/2,
		    x, y + height/2, z - width/2,
		    x, y - height/2, z - width/2);
  } else {

    fprintf(stderr, "Error: Definition of plane %s unknown\n", plane);
    exit(1);
  }
}

void mcdis_circle(char *plane, double x, double y, double z, double r){
  printf("MCDISPLAY: mcdiscircle('%s',%g,%g,%g,%g)\n", plane, x, y, z, r);
}

/* A zero axis n=(0,0,0) has no direction: draw along +y, the identity orientation
 * of the --trace=2 primitives, and warn once (to stderr, outside the MCDISPLAY stream) */
static void mcdis_check_axis(const char *what, double *nx, double *ny, double *nz){
  static int warned = 0;
  if (*nx == 0 && *ny == 0 && *nz == 0) {
    if (!warned++)
      fprintf(stderr, "Warning: mcdisplay %s() called with axis n=(0,0,0), using (0,1,0) "
              "(further occurrences not reported)\n", what);
    *ny = 1;
  }
}

void mcdis_new_circle(double x, double y, double z, double r, double nx, double ny, double nz){
  mcdis_check_axis("new_circle", &nx, &ny, &nz);
  printf("MCDISPLAY: mcdisnew_circle(%g,%g,%g,%g,%g,%g,%g)\n", x, y, z, r, nx, ny, nz);
}


/* Draws a circle with center (x,y,z), radius (r), and in the plane
 * with normal (nx,ny,nz)*/
void mcdis_Circle(double x, double y, double z, double r, double nx, double ny, double nz){
    int i;
    mcdis_check_axis("Circle", &nx, &ny, &nz);
    if(nx==0 && ny && nz==0){
        for (i=0;i<24; i++){
            mcdis_line(x+r*sin(i*2*PI/24),y,z+r*cos(i*2*PI/24),
                    x+r*sin((i+1)*2*PI/24),y,z+r*cos((i+1)*2*PI/24));
        }
    }else{
        double mx,my,mz;
        /*generate perpendicular vector using (nx,ny,nz) and (0,1,0)*/
        vec_prod(mx,my,mz, 0,1,0, nx,ny,nz);
        NORM(mx,my,mz);
        /*draw circle*/
        for (i=0;i<24; i++){
            double ux,uy,uz;
            double wx,wy,wz;
            rotate(ux,uy,uz, mx,my,mz, i*2*PI/24, nx,ny,nz);
            rotate(wx,wy,wz, mx,my,mz, (i+1)*2*PI/24, nx,ny,nz);
            mcdis_line(x+ux*r,y+uy*r,z+uz*r,
                    x+wx*r,y+wy*r,z+wz*r);
        }
    }
}


/*  OLD IMPLEMENTATION
    draws a box with center at (x, y, z) and
    width (deltax), height (deltay), length (deltaz) */
void mcdis_legacy_box(double x, double y, double z,
	       double width, double height, double length){

  mcdis_rectangle("xy", x, y, z-length/2, width, height);
  mcdis_rectangle("xy", x, y, z+length/2, width, height);
  mcdis_line(x-width/2, y-height/2, z-length/2,
	     x-width/2, y-height/2, z+length/2);
  mcdis_line(x-width/2, y+height/2, z-length/2,
	     x-width/2, y+height/2, z+length/2);
  mcdis_line(x+width/2, y-height/2, z-length/2,
	     x+width/2, y-height/2, z+length/2);
  mcdis_line(x+width/2, y+height/2, z-length/2,
	     x+width/2, y+height/2, z+length/2);
}

/* --trace=1 box: the legacy box with its local y axis rotated onto (nx,ny,nz),
 * as drawn at --trace=2 */
static void mcdis_rotated_box(double x, double y, double z,
	       double width, double height, double length, double nx, double ny, double nz){
  double c[8][3], ax, ay, az;
  int i, j;
  NORM(nx,ny,nz);
  if (nx == 0 && ny > 0 && nz == 0) {
    mcdis_legacy_box(x, y, z, width, height, length);
    return;
  }
  vec_prod(ax,ay,az, 0,1,0, nx,ny,nz);
  if (ax == 0 && az == 0) az = 1; /* n = -y: half turn around z */
  for (i = 0; i < 8; i++) {
    double px = (i & 1 ? 0.5 : -0.5)*width;
    double py = (i & 2 ? 0.5 : -0.5)*height;
    double pz = (i & 4 ? 0.5 : -0.5)*length;
    rotate(c[i][0],c[i][1],c[i][2], px,py,pz, acos(ny < -1 ? -1 : ny), ax,ay,az);
  }
  /* 12 edges: corners differing in one bit */
  for (i = 0; i < 8; i++)
    for (j = 1; j < 8; j <<= 1)
      if (!(i & j))
        mcdis_line(x+c[i][0], y+c[i][1], z+c[i][2],
                   x+c[i|j][0], y+c[i|j][1], z+c[i|j][2]);
}

/*  NEW 3D IMPLEMENTATION OF BOX SUPPORTS HOLLOW ALSO
    draws a box with center at (x, y, z) and
    width (deltax), height (deltay), length (deltaz) */
void mcdis_box(double x, double y, double z,
	       double width, double height, double length, double thickness, double nx, double ny, double nz){
  mcdis_check_axis("box", &nx, &ny, &nz);
  if (mcdotrace==2) {
    printf("MCDISPLAY: mcdisbox(%g,%g,%g,%g,%g,%g,%g,%g,%g,%g)\n", x, y, z, width, height, length, thickness, nx, ny, nz);
  } else {
    mcdis_rotated_box(x, y, z, width, height, length, nx, ny, nz);
    /* hollow: closed inner cavity, as in e.g. Incoherent */
    if (thickness > 0 && width-2*thickness > 0 && height-2*thickness > 0 && length-2*thickness > 0)
      mcdis_rotated_box(x, y, z, width-2*thickness, height-2*thickness, length-2*thickness, nx, ny, nz);
  }
}


/* OLD IMPLEMENTATION
Draws a cylinder with center at (x,y,z) with extent (r,height).
 * The cylinder axis is along the vector nx,ny,nz. */
void mcdis_legacy_cylinder( double x, double y, double z,
        double r, double height, int N, double nx, double ny, double nz){
    int i;
    /*no lines make little sense - so trigger the default*/
    if(N<=0) N=5;

    NORM(nx,ny,nz);
    double h_2=height/2.0;
    mcdis_Circle(x+nx*h_2,y+ny*h_2,z+nz*h_2,r,nx,ny,nz);
    mcdis_Circle(x-nx*h_2,y-ny*h_2,z-nz*h_2,r,nx,ny,nz);

    double mx,my,mz;
    /*generate perpendicular vector using (nx,ny,nz) and (0,1,0)*/
    if(nx==0 && ny && nz==0){
        mx=my=0;mz=1;
    }else{
        vec_prod(mx,my,mz, 0,1,0, nx,ny,nz);
        NORM(mx,my,mz);
    }
    /*draw circle*/
    for (i=0; i<24; i++){
        double ux,uy,uz;
        rotate(ux,uy,uz, mx,my,mz, i*2*PI/24, nx,ny,nz);
        mcdis_line(x+nx*h_2+ux*r, y+ny*h_2+uy*r, z+nz*h_2+uz*r,
                 x-nx*h_2+ux*r, y-ny*h_2+uy*r, z-nz*h_2+uz*r);
    }
}

/* NEW 3D IMPLEMENTATION ALSO SUPPORTING HOLLOW
Draws a cylinder with center at (x,y,z) with extent (r,height).
 * The cylinder axis is along the vector nx,ny,nz.*/
void mcdis_cylinder( double x, double y, double z,
        double r, double height, double thickness, double nx, double ny, double nz){
  mcdis_check_axis("cylinder", &nx, &ny, &nz);
  if (mcdotrace==2) {
      printf("MCDISPLAY: mcdiscylinder(%g, %g, %g, %g, %g, %g, %g, %g, %g)\n",
         x, y, z, r, height, thickness, nx, ny, nz);
  } else {
    mcdis_legacy_cylinder(x, y, z,
			  r, height, 12, nx, ny, nz);
    /* hollow: closed inner cavity, as in e.g. Incoherent */
    if (thickness > 0 && r-thickness > 0 && height-2*thickness > 0)
      mcdis_legacy_cylinder(x, y, z,
			    r-thickness, height-2*thickness, 12, nx, ny, nz);
  }
}

/* Draws a cone with center at (x,y,z) with extent (r,height).
 * The cone axis is along the vector nx,ny,nz.*/
void mcdis_cone( double x, double y, double z,
        double r, double height, double nx, double ny, double nz){
  mcdis_check_axis("cone", &nx, &ny, &nz);
  if (mcdotrace==2) {
    printf("MCDISPLAY: mcdiscone(%g, %g, %g, %g, %g, %g, %g, %g)\n",
       x, y, z, r, height, nx, ny, nz);
  } else {
    /* (x,y,z) is the cone centre, as drawn at --trace=2 */
    NORM(nx,ny,nz);
    x -= 0.5*height*nx; y -= 0.5*height*ny; z -= 0.5*height*nz;
    mcdis_Circle(x, y, z, r, nx, ny, nz);
    mcdis_Circle(x+0.25*height*nx, y+0.25*height*ny, z+0.25*height*nz, 0.75*r, nx, ny, nz);
    mcdis_Circle(x+0.5*height*nx, y+0.5*height*ny, z+0.5*height*nz, 0.5*r, nx, ny, nz);
    mcdis_Circle(x+0.75*height*nx, y+0.75*height*ny, z+0.75*height*nz, 0.25*r, nx, ny, nz);
    mcdis_line(x, y, z, x+height*nx, y+height*ny, z+height*nz);
  }
}

/* Draws a disc with center at (x,y,z) with extent (r).
 * The disc axis is along the vector nx,ny,nz.*/
void mcdis_disc( double x, double y, double z,
        double r, double nx, double ny, double nz){
  mcdis_check_axis("disc", &nx, &ny, &nz);
  printf("MCDISPLAY: mcdisdisc(%g, %g, %g, %g, %g, %g, %g)\n",
     x, y, z, r, nx, ny, nz);
}

/* Draws a annulus with center at (x,y,z) with extent (outer radius) and remove inner thickness.
 * The annulus axis is along the vector nx,ny,nz.*/
void mcdis_annulus( double x, double y, double z,
        double outer_radius, double thickness, double nx, double ny, double nz){
  mcdis_check_axis("annulus", &nx, &ny, &nz);
  printf("MCDISPLAY: mcdisannulus(%g, %g, %g, %g, %g, %g, %g, %g)\n",
     x, y, z, outer_radius, thickness, nx, ny, nz);
}

/* draws a sphere with center at (x,y,z) with extent (r)*/
void mcdis_sphere(double x, double y, double z, double r){
  if (mcdotrace==2) {
    printf("MCDISPLAY: mcdissphere(%g,%g,%g,%g)\n", x, y, z, r);
  } else {
    double nx,ny,nz;
    int i;
    int N=12;

    nx=0;ny=0;nz=1;
    mcdis_Circle(x,y,z,r,nx,ny,nz);
    for (i=1;i<N;i++){
        rotate(nx,ny,nz, nx,ny,nz, PI/N, 0,1,0);
        mcdis_Circle(x,y,z,r,nx,ny,nz);
    }
    /*lastly draw a great circle perpendicular to all N circles*/
    //mcdis_Circle(x,y,z,radius,1,0,0);

    for (i=1;i<=N;i++){
        double yy=-r+ 2*r*((double)i/(N+1));
        mcdis_Circle(x,y+yy ,z,  sqrt(r*r-yy*yy) ,0,1,0);
    }
  }
}
/* POLYHEDRON IMPLEMENTATION*/

void mcdis_polyhedron(char *vertices_faces){
  printf("MCDISPLAY: polyhedron %s\n", vertices_faces);
}

/* POLYGON IMPLEMENTATION */
void mcdis_polygon(int count, ...){
  va_list ap;
  double *x,*y,*z;

  double x0=0,y0=0,z0=0; /* Used for centre-of-mass in trace==2 */

  if (count < 1) return;
  x=calloc(count, sizeof(double));
  y=calloc(count, sizeof(double));
  z=calloc(count, sizeof(double));
  if (!x || !y || !z) {
    fprintf(stderr,"Error initializing polygon set size %i\n",count);
    exit(-1);
  }
  va_start(ap, count);
  // Fallback for trace==1 is multiline, one rank higher
  if (mcdotrace==1) {
    printf("MCDISPLAY: multiline(%i,",count+1);
  }
  
  int j;
  for (j=0; j<count; j++) {
    x[j] = va_arg(ap, double);
    y[j] = va_arg(ap, double);
    z[j] = va_arg(ap, double);
    if (mcdotrace==1) {
      printf("%g,%g,%g,",x[j],y[j],z[j]);
    } else {
      // Calculation of polygon centre of mass
      x0 += x[j]; y0 += y[j]; z0 += z[j];
    }
  }
  va_end(ap);

  /* Patch data for multiline(count+1, ... use 0th point*/
  if (mcdotrace==1) {
    printf("%g,%g,%g)\n",x[0],y[0],z[0]);
  } else {
    x0 /= count; y0 /= count; z0 /= count;
    /* Build up a json string for a "polyhedron" */
    int faceSize;
    int vtxSize;
    if (count > 3) {
      /* Split in triangles - as many as polygon rank */
      faceSize=count;
      vtxSize=count+1;
    } else {
      faceSize=1;
      vtxSize=count;
    }
    
    /* Upper bound: a vertex "[%g, %g, %g], " is at most 3*13+8 chars, a face
       "{ \"face\": [%d, %d, %d]}, " at most 3*11+17 */
    size_t estimated_size = 64 + (size_t)vtxSize*48 + (size_t)faceSize*64;

    char *json_string = malloc(estimated_size);
    if (json_string == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(-1);
    }

    char *ptr = json_string;
    ptr += sprintf(ptr, "{ \"vertices\": [");

    if (count==3) { // Single, basic triangle
      ptr += sprintf(ptr, "[%g, %g, %g], [%g, %g, %g], [%g, %g, %g]", x[0], y[0], z[0], x[1], y[1], z[1], x[2], y[2], z[2]);
    } else {
      for (int i = 0; i < vtxSize-1; i++) {
        ptr += sprintf(ptr, "[%g, %g, %g]", x[i], y[i], z[i]);
        if (i < vtxSize - 2) {
	  ptr += sprintf(ptr, ", ");
        } else {
	  ptr += sprintf(ptr, ", [%g, %g, %g]", x0, y0, z0);
	}
      }
    }
    ptr += sprintf(ptr, "], \"faces\": [");
    if (count==3) { // Single, basic triangle, 1 face...
      ptr += sprintf(ptr, "{ \"face\": [");
      ptr += sprintf(ptr, "0, 1, 2");
      ptr += sprintf(ptr, "]}");
    } else {
      /* Fan of triangles (i, i+1, centre), all with the polygon's own winding */
      for (int i = 0; i < faceSize; i++) {
        ptr += sprintf(ptr, "{ \"face\": [");
	ptr += sprintf(ptr, "%d, %d, %d", i, (i+1) % count, count);
	ptr += sprintf(ptr, "]}");
	if (i < faceSize-1) {
	  ptr += sprintf(ptr, ", ");
	}
      }
    }
    ptr += sprintf(ptr, "]}");
    mcdis_polyhedron(json_string);

    free(json_string);
  }
  free(x);free(y);free(z);
}
/* END NEW POLYGON IMPLEMENTATION*/

/*
void polygon(double x1, double y1, double z1,
                double x2, double y2, double z2){
  printf("MCDISPLAY: polygon(2,%g,%g,%g,%g,%g,%g)\n",
         x1,y1,z1,x2,y2,z2);
}
*/

/* SECTION: coordinates handling ============================================ */

/*******************************************************************************
* Since we use a lot of geometric calculations using Cartesian coordinates,
* we collect some useful routines here. However, it is also permissible to
* work directly on the underlying struct coords whenever that is most
* convenient (that is, the type Coords is not abstract).
*
* Coordinates are also used to store rotation angles around x/y/z axis.
*
* Since coordinates are used much like a basic type (such as double), the
* structure itself is passed and returned, rather than a pointer.
*
* At compile-time, the values of the coordinates may be unknown (for example
* a motor position). Hence coordinates are general expressions and not simple
* numbers. For this we used the type Coords_exp which has three CExp
* fields. For runtime (or calculations possible at compile time), we use
* Coords which contains three double fields.
*******************************************************************************/

/* coords_set: Assign coordinates. */
Coords coords_set(MCNUM x, MCNUM y, MCNUM z)
{
  Coords a;

  a.x = x;
  a.y = y;
  a.z = z;
  return a;
}

/* coords_get: get coordinates. Required when 'x','y','z' are #defined as ray pars */
Coords coords_get(Coords a, MCNUM *x, MCNUM *y, MCNUM *z)
{
  *x = a.x;
  *y = a.y;
  *z = a.z;
  return a;
}

/* coords_add: Add two coordinates. */
Coords coords_add(Coords a, Coords b)
{
  Coords c;

  c.x = a.x + b.x;
  c.y = a.y + b.y;
  c.z = a.z + b.z;
  if (fabs(c.z) < 1e-14) c.z=0.0;
  return c;
}

/* coords_sub: Subtract two coordinates. */
Coords coords_sub(Coords a, Coords b)
{
  Coords c;

  c.x = a.x - b.x;
  c.y = a.y - b.y;
  c.z = a.z - b.z;
  if (fabs(c.z) < 1e-14) c.z=0.0;
  return c;
}

/* coords_neg: Negate coordinates. */
Coords coords_neg(Coords a)
{
  Coords b;

  b.x = -a.x;
  b.y = -a.y;
  b.z = -a.z;
  return b;
}

/* coords_scale: Scale a vector. */
Coords coords_scale(Coords b, double scale) {
  Coords a;

  a.x = b.x*scale;
  a.y = b.y*scale;
  a.z = b.z*scale;
  return a;
}

/* coords_sp: Scalar product: a . b */
double coords_sp(Coords a, Coords b) {
  double value;

  value = a.x*b.x + a.y*b.y + a.z*b.z;
  return value;
}

/* coords_xp: Cross product: a = b x c. */
Coords coords_xp(Coords b, Coords c) {
  Coords a;

  a.x = b.y*c.z - c.y*b.z;
  a.y = b.z*c.x - c.z*b.x;
  a.z = b.x*c.y - c.x*b.y;
  return a;
}

/* coords_len: Gives length of coords set. */
double coords_len(Coords a) {
  return sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
}

/* coords_mirror: Mirror a in plane (through the origin) defined by normal n*/
Coords coords_mirror(Coords a, Coords n) {
  double t = scalar_prod(n.x, n.y, n.z, n.x, n.y, n.z);
  Coords b;
  if (t!=1) {
    t = sqrt(t);
    n.x /= t;
    n.y /= t;
    n.z /= t;
  }
  t=scalar_prod(a.x, a.y, a.z, n.x, n.y, n.z);
  b.x = a.x-2*t*n.x;
  b.y = a.y-2*t*n.y;
  b.z = a.z-2*t*n.z;
  return b;
}

/* coords_print: Print out vector values. */
void coords_print(Coords a) {
  #ifndef OPENACC
  fprintf(stdout, "(%f, %f, %f)\n", a.x, a.y, a.z);
  #endif
  return;
}

mcstatic void coords_norm(Coords* c) {
	double temp = coords_sp(*c,*c);

	// Skip if we will end dividing by zero
	if (temp == 0) return;

	temp = sqrt(temp);

	c->x /= temp;
	c->y /= temp;
	c->z /= temp;
}

/* coords_test_zero: check if zero vector*/
int coords_test_zero(Coords a){
  return ( a.x==0 && a.y==0 && a.z==0 );
}

/*******************************************************************************
* The Rotation type implements a rotation transformation of a coordinate
* system in the form of a double[3][3] matrix.
*
* Contrary to the Coords type in coords.c, rotations are passed by
* reference. Functions that yield new rotations do so by writing to an
* explicit result parameter; rotations are not returned from functions. The
* reason for this is that arrays cannot by returned from functions (though
* structures can; thus an alternative would have been to wrap the
* double[3][3] array up in a struct). Such are the ways of C programming.
*
* A rotation represents the tranformation of the coordinates of a vector when
* changing between coordinate systems that are rotated with respect to each
* other. For example, suppose that coordinate system Q is rotated 45 degrees
* around the Z axis with respect to coordinate system P. Let T be the
* rotation transformation representing a 45 degree rotation around Z. Then to
* get the coordinates of a vector r in system Q, apply T to the coordinates
* of r in P. If r=(1,0,0) in P, it will be (sqrt(1/2),-sqrt(1/2),0) in
* Q. Thus we should be careful when interpreting the sign of rotation angles:
* they represent the rotation of the coordinate systems, not of the
* coordinates (which has opposite sign).
*******************************************************************************/

/*******************************************************************************
* rot_set_rotation: Get transformation for rotation first phx around x axis,
* then phy around y, then phz around z.
*******************************************************************************/
void rot_set_rotation(Rotation t, double phx, double phy, double phz)
{
  if ((phx == 0) && (phy == 0) && (phz == 0)) {
    t[0][0] = 1.0;
    t[0][1] = 0.0;
    t[0][2] = 0.0;
    t[1][0] = 0.0;
    t[1][1] = 1.0;
    t[1][2] = 0.0;
    t[2][0] = 0.0;
    t[2][1] = 0.0;
    t[2][2] = 1.0;
  } else {
    double cx = cos(phx);
    double sx = sin(phx);
    double cy = cos(phy);
    double sy = sin(phy);
    double cz = cos(phz);
    double sz = sin(phz);

    t[0][0] = cy*cz;
    t[0][1] = sx*sy*cz + cx*sz;
    t[0][2] = sx*sz - cx*sy*cz;
    t[1][0] = -cy*sz;
    t[1][1] = cx*cz - sx*sy*sz;
    t[1][2] = sx*cz + cx*sy*sz;
    t[2][0] = sy;
    t[2][1] = -sx*cy;
    t[2][2] = cx*cy;
  }
}

/*******************************************************************************
* rot_test_identity: Test if rotation is identity
*******************************************************************************/
int rot_test_identity(Rotation t)
{
  return (t[0][0] + t[1][1] + t[2][2] == 3);
}

/*******************************************************************************
* rot_mul: Matrix multiplication of transformations (this corresponds to
* combining transformations). After rot_mul(T1, T2, T3), doing T3 is
* equal to doing first T2, then T1.
* Note that T3 must not alias (use the same array as) T1 or T2.
*******************************************************************************/
void rot_mul(Rotation t1, Rotation t2, Rotation t3)
{
  if (rot_test_identity(t1)) {
    rot_copy(t3, t2);
  } else if (rot_test_identity(t2)) {
    rot_copy(t3, t1);
  } else {
    int i,j;
    for(i = 0; i < 3; i++)
      for(j = 0; j < 3; j++)
	t3[i][j] = t1[i][0]*t2[0][j] + t1[i][1]*t2[1][j] + t1[i][2]*t2[2][j];
  }
}

/*******************************************************************************
* rot_copy: Copy a rotation transformation (arrays cannot be assigned in C).
*******************************************************************************/
void rot_copy(Rotation dest, Rotation src)
{
  int i,j;
  for(i = 0; i < 3; i++)
    for(j = 0; j < 3; j++)
      dest[i][j] = src[i][j];
}

/*******************************************************************************
* rot_transpose: Matrix transposition, which is inversion for Rotation matrices
*******************************************************************************/
void rot_transpose(Rotation src, Rotation dst)
{
  dst[0][0] = src[0][0];
  dst[0][1] = src[1][0];
  dst[0][2] = src[2][0];
  dst[1][0] = src[0][1];
  dst[1][1] = src[1][1];
  dst[1][2] = src[2][1];
  dst[2][0] = src[0][2];
  dst[2][1] = src[1][2];
  dst[2][2] = src[2][2];
}

/*******************************************************************************
* rot_apply: returns t*a
*******************************************************************************/
Coords rot_apply(Rotation t, Coords a)
{
  Coords b;
  if (rot_test_identity(t)) {
    return a;
  } else {
    b.x = t[0][0]*a.x + t[0][1]*a.y + t[0][2]*a.z;
    b.y = t[1][0]*a.x + t[1][1]*a.y + t[1][2]*a.z;
    b.z = t[2][0]*a.x + t[2][1]*a.y + t[2][2]*a.z;
    return b;
  }
}

/**
 * Pretty-printing of rotation matrices.
 */
void rot_print(Rotation rot) {
	printf("[ %4.2f %4.2f %4.2f ]\n",
			rot[0][0], rot[0][1], rot[0][2]);
	printf("[ %4.2f %4.2f %4.2f ]\n",
			rot[1][0], rot[1][1], rot[1][2]);
	printf("[ %4.2f %4.2f %4.2f ]\n\n",
			rot[2][0], rot[2][1], rot[2][2]);
}

/**
 * Vector product: used by vec_prod (mccode-r.h). Use coords_xp for Coords.
 */
void vec_prod_func(double *x, double *y, double *z,
		double x1, double y1, double z1,
		double x2, double y2, double z2) {
    *x = (y1)*(z2) - (y2)*(z1);
    *y = (z1)*(x2) - (z2)*(x1);
    *z = (x1)*(y2) - (x2)*(y1);
}

/**
 * Scalar product: use coords_sp for Coords.
 */
double scalar_prod(
		double x1, double y1, double z1,
		double x2, double y2, double z2) {
	return ((x1 * x2) + (y1 * y2) + (z1 * z2));
}

mcstatic void norm_func(double *x, double *y, double *z) {
	double temp = (*x * *x) + (*y * *y) + (*z * *z);
	if (temp != 0) {
		temp = sqrt(temp);
		*x /= temp;
		*y /= temp;
		*z /= temp;
	}
}


/* SECTION: GPU algorithms ================================================== */


/*
*  FUNNEL SPLIT, in two steps.
*
*  funnel_compact: copy the live rays of particles[0:len] to save, one thread
*  per ray. Their order in save is not deterministic. Returns their number L.
*
*  funnel_split_expand: write copies first, first+1, ... of the L rays in save
*  to particles, as many as fit in buffer_len and at most up to copy N-1, with
*  weight p/N. Copy 0 keeps its random state; copy j > 0 is reseeded from that
*  state and j, so results do not depend on buffer size or ray order.
*  Returns the number of rays written.
*/
#ifdef FUNNEL
long funnel_compact(_class_particle* particles, _class_particle* save, long len, long buffer_len) {
  long L = 0;
  #pragma acc parallel loop present(particles[0:buffer_len], save[0:buffer_len]) copy(L)
  for (long i = 0; i < len; i++) {
    if (!particles[i]._absorbed) {
      long k;
      #pragma acc atomic capture
      k = L++;
      save[k] = particles[i];
    }
  }
  return L;
}

long funnel_split_expand(_class_particle* particles, _class_particle* save, long L, long first, long N, long buffer_len) {
  long m = buffer_len / L;
  if (m > N - first) m = N - first;
  #pragma acc parallel loop present(particles[0:buffer_len], save[0:buffer_len])
  for (long t = 0; t < m*L; t++) {
    long j = first + t / L;
    _class_particle* _particle = &particles[t];
    *_particle = save[t % L];
    _particle->p /= N;
    if (j > 0) {
      randstate_t s = (randstate_t)j;
      #pragma acc loop seq
      for (int r = 0; r < RANDSTATE_LEN; r++) s = _hash(s ^ _particle->randstate[r]);
      srandom(s);
    }
  }
  return m*L;
}
#endif

/* particle_uservar_offset: byte offset of a USERVAR in _class_particle, see
   PARTICLE_USERVAR. Host only, uses the cogen'd particle_getvar_void. */
long particle_uservar_offset(char *name, char *compname) {
  char fullname[256];
  int s = 1;
  _class_particle tmp;
  if (compname)
    snprintf(fullname, sizeof(fullname), "%s_%i", name, _getcomp_index(compname));
  else
    snprintf(fullname, sizeof(fullname), "%s", name);
  char *ptr = (char*)particle_getvar_void(&tmp, fullname, &s);
  if (s) {
    fprintf(stderr, "Error: no USERVAR %s (component %s)\n", fullname, compname ? compname : "none");
    exit(-1);
  }
  return ptr - (char*)&tmp;
}

/*******************************************************************************
* mccoordschange: applies rotation to (x y z) and (vx vy vz) and Spin (sx,sy,sz)
*******************************************************************************/
void mccoordschange(Coords a, Rotation t, _class_particle *particle)
{
  Coords b, c;

  b.x = particle->x;
  b.y = particle->y;
  b.z = particle->z;
  c = rot_apply(t, b);
  b = coords_add(c, a);
  particle->x = b.x;
  particle->y = b.y;
  particle->z = b.z;

#if MCCODE_PARTICLE_CODE == 2112
    if (particle->vz != 0.0 || particle->vx != 0.0 || particle->vy != 0.0)
      mccoordschange_polarisation(t, &(particle->vx), &(particle->vy), &(particle->vz));

    if (particle->sz != 0.0 || particle->sx != 0.0 || particle->sy != 0.0)
      mccoordschange_polarisation(t, &(particle->sx), &(particle->sy), &(particle->sz));
#elif MCCODE_PARTICLE_CODE == 22
    if (particle->kz != 0.0 || particle->kx != 0.0 || particle->ky != 0.0)
      mccoordschange_polarisation(t, &(particle->kx), &(particle->ky), &(particle->kz));

    if (particle->Ez != 0.0 || particle->Ex != 0.0 || particle->Ey != 0.0)
      mccoordschange_polarisation(t, &(particle->Ex), &(particle->Ey), &(particle->Ez));
#endif
}

/*******************************************************************************
* mccoordschange_polarisation: applies rotation to vector (sx sy sz)
*******************************************************************************/
void mccoordschange_polarisation(Rotation t, double *sx, double *sy, double *sz)
{
  Coords b, c;

  b.x = *sx;
  b.y = *sy;
  b.z = *sz;
  c = rot_apply(t, b);
  *sx = c.x;
  *sy = c.y;
  *sz = c.z;
}

/* SECTION: vector math  ==================================================== */

/* normal_vec_func: Compute normal vector to (x,y,z). */
void normal_vec(double *nx, double *ny, double *nz,
                double x, double y, double z)
{
  double ax = fabs(x);
  double ay = fabs(y);
  double az = fabs(z);
  double l;
  if(x == 0 && y == 0 && z == 0)
  {
    *nx = 0;
    *ny = 0;
    *nz = 0;
    return;
  }
  if(ax < ay)
  {
    if(ax < az)
    {                           /* Use X axis */
      l = sqrt(z*z + y*y);
      *nx = 0;
      *ny = z/l;
      *nz = -y/l;
      return;
    }
  }
  else
  {
    if(ay < az)
    {                           /* Use Y axis */
      l = sqrt(z*z + x*x);
      *nx = z/l;
      *ny = 0;
      *nz = -x/l;
      return;
    }
  }
  /* Use Z axis */
  l = sqrt(y*y + x*x);
  *nx = y/l;
  *ny = -x/l;
  *nz = 0;
} /* normal_vec */

/*******************************************************************************
 * solve_2nd_order: second order equation solve: A*t^2 + B*t + C = 0
 * solve_2nd_order(&t1, NULL, A,B,C)
 *   returns 0 if no solution was found, or set 't1' to the smallest positive
 *   solution.
 * solve_2nd_order(&t1, &t2, A,B,C)
 *   same as with &t2=NULL, but also returns the second solution.
 * EXAMPLE usage for intersection of a trajectory with a plane in gravitation
 * field (gx,gy,gz):
 * The neutron starts at point r=(x,y,z) with velocityv=(vx vy vz). The plane
 * has a normal vector n=(nx,ny,nz) and contains the point W=(wx,wy,wz).
 * The problem consists in solving the 2nd order equation:
 *      1/2.n.g.t^2 + n.v.t + n.(r-W) = 0
 * so that A = 0.5 n.g; B = n.v; C = n.(r-W);
 * Without acceleration, t=-n.(r-W)/n.v
 ******************************************************************************/
int solve_2nd_order_old(double *t1, double *t2,
                  double A,  double B,  double C)
{
  int ret=0;

  if (!t1) return 0;
  *t1 = 0;
  if (t2) *t2=0;

  if (fabs(A) < 1E-10) /* approximate to linear equation: A ~ 0 */
  {
    if (B) {  *t1 = -C/B; ret=1; if (t2) *t2=*t1; }
    /* else no intersection: A=B=0 ret=0 */
  }
  else
  {
    double D;
    D = B*B - 4*A*C;
    if (D >= 0) /* Delta > 0: two solutions */
    {
      double sD, dt1, dt2;
      sD = sqrt(D);
      dt1 = (-B + sD)/2/A;
      dt2 = (-B - sD)/2/A;
      /* we identify very small values with zero */
      if (fabs(dt1) < 1e-10) dt1=0.0;
      if (fabs(dt2) < 1e-10) dt2=0.0;

      /* now we choose the smallest positive solution */
      if      (dt1<=0.0 && dt2>0.0) ret=2; /* dt2 positive */
      else if (dt2<=0.0 && dt1>0.0) ret=1; /* dt1 positive */
      else if (dt1> 0.0 && dt2>0.0)
      {  if (dt1 < dt2) ret=1; else ret=2; } /* all positive: min(dt1,dt2) */
      /* else two solutions are negative. ret=-1 */
      if (ret==1) { *t1 = dt1;  if (t2) *t2=dt2; }
      else        { *t1 = dt2;  if (t2) *t2=dt1; }
      ret=2;  /* found 2 solutions and t1 is the positive one */
    } /* else Delta <0: no intersection. ret=0 */
  }
  return(ret);
} /* solve_2nd_order */

int solve_2nd_order(double *t0, double *t1, double A, double B, double C){
  int retval=0;
  double sign=copysign(1.0,B);
  double dt0,dt1;

  dt0=0;
  dt1=0;
  *t0=0;
  if(t1){ *t1=0;}

  /*protect against rounding errors by locally equating DBL_EPSILON with 0*/
  if (fabs(A)<DBL_EPSILON){
    A=0;
  }
  if (fabs(B)<DBL_EPSILON){
    B=0;
  }
  if (fabs(C)<DBL_EPSILON){
    C=0;
  }

  /*check if coefficient are sane*/
  if( A==0  && B==0){
    retval=0;
  }else{
    if(A==0){
      /*equation is linear*/
      dt0=-C/B;
      retval=1;
    }else if (C==0){
      /*one root is 0*/
      if(sign<0){
        dt0=0;dt1=-B/A;
      }else{
        dt0=-B/A;dt1=0;
      }
      retval=2;
    }else{
      /*a regular 2nd order eq. Also works out fine for B==0.*/
      double D;
      D=B*B-4*A*C;
      if (D>=0){
        dt0=(-B - sign*sqrt(B*B-4*A*C))/(2*A);
        dt1=C/(A*dt0);
        retval=2;
      }else{
        /*no real roots*/
        retval=0;
      }
    }
    /*sort the solutions*/
    if (retval==1){
      /*put both solutions in t0 and t1*/
      *t0=dt0;
      if(t1) *t1=dt1;
    }else{
      /*we have two solutions*/
      /*swap if both are positive and t1 smaller than t0 or t1 the only positive*/
      int swap=0;
      if(dt1>0 && ( dt1<dt0 || dt0<=0) ){
        swap=1;
      }
      if (swap){
        *t0=dt1;
        if(t1) *t1=dt0;
      }else{
        *t0=dt0;
        if(t1) *t1=dt1;
      }
    }

  }
  return retval;

} /*solve_2nd_order_improved*/


/*******************************************************************************
 * randvec_target_circle: Choose random direction towards target at (x,y,z)
 * with given radius.
 * If radius is zero, choose random direction in full 4PI, no target.
 ******************************************************************************/
void _randvec_target_circle(double *xo, double *yo, double *zo, double *solid_angle,
        double xi, double yi, double zi, double radius,
        _class_particle* _particle)
{
  double l2, phi, theta, nx, ny, nz, xt, yt, zt, xu, yu, zu;

  if(radius == 0.0)
  {
    /* No target, choose uniformly a direction in full 4PI solid angle. */
    theta = acos(1 - rand0max(2));
    phi = rand0max(2 * PI);
    if(solid_angle)
      *solid_angle = 4*PI;
    nx = 1;
    ny = 0;
    nz = 0;
    yi = sqrt(xi*xi+yi*yi+zi*zi);
    zi = 0;
    xi = 0;
  }
  else
  {
    double costheta0;
    l2 = xi*xi + yi*yi + zi*zi; /* sqr Distance to target. */
    costheta0 = sqrt(l2/(radius*radius+l2));
    if (radius < 0) costheta0 *= -1;
    if(solid_angle)
    {
      /* Compute solid angle of target as seen from origin. */
        *solid_angle = 2*PI*(1 - costheta0);
    }

    /* Now choose point uniformly on circle surface within angle theta0 */
    theta = acos (1 - rand0max(1 - costheta0)); /* radius on circle */
    phi = rand0max(2 * PI); /* rotation on circle at given radius */
    /* Now, to obtain the desired vector rotate (xi,yi,zi) angle theta around a
       perpendicular axis u=i x n and then angle phi around i. */
    if(xi == 0 && zi == 0)
    {
      nx = 1;
      ny = 0;
      nz = 0;
    }
    else
    {
      nx = -zi;
      nz = xi;
      ny = 0;
    }
  }

  /* [xyz]u = [xyz]i x n[xyz] (usually vertical) */
  vec_prod(xu,  yu,  zu, xi, yi, zi,        nx, ny, nz);
  /* [xyz]t = [xyz]i rotated theta around [xyz]u */
  rotate  (xt,  yt,  zt, xi, yi, zi, theta, xu, yu, zu);
  /* [xyz]o = [xyz]t rotated phi around n[xyz] */
  rotate (*xo, *yo, *zo, xt, yt, zt, phi, xi, yi, zi);
}
/* randvec_target_circle */

/*******************************************************************************
 * randvec_target_rect_angular: Choose random direction towards target at
 * (xi,yi,zi) with given ANGULAR dimension height x width. height=phi_x=[0,PI],
 * width=phi_y=[0,2*PI] (radians)
 * If height or width is zero, choose random direction in full 4PI, no target.
 *******************************************************************************/
void _randvec_target_rect_angular(double *xo, double *yo, double *zo, double *solid_angle,
        double xi, double yi, double zi, double width, double height, Rotation A,
        _class_particle* _particle)
{
  double theta, phi, nx, ny, nz, xt, yt, zt, xu, yu, zu;
  Coords tmp;
  Rotation Ainverse;

  rot_transpose(A, Ainverse);

  if(height == 0.0 || width == 0.0)
  {
    randvec_target_circle(xo, yo, zo, solid_angle, xi, yi, zi, 0);
    return;
  }
  else
  {
    if(solid_angle)
    {
      /* Compute solid angle of target as seen from origin. */
      *solid_angle = 2*fabs(width*sin(height/2));
    }

    /* Go to global coordinate system */

    tmp = coords_set(xi, yi, zi);
    tmp = rot_apply(Ainverse, tmp);
    coords_get(tmp, &xi, &yi, &zi);

    /* Now choose point uniformly on the unit sphere segment with angle theta/phi */
    phi   = width*randpm1()/2.0;
    theta = asin(randpm1()*sin(height/2.0));
    /* Now, to obtain the desired vector rotate (xi,yi,zi) angle theta around
       n, and then phi around u. */
    if(xi == 0 && zi == 0)
    {
      nx = 1;
      ny = 0;
      nz = 0;
    }
    else
    {
      nx = -zi;
      nz = xi;
      ny = 0;
    }
  }

  /* [xyz]u = [xyz]i x n[xyz] (usually vertical) */
  vec_prod(xu,  yu,  zu, xi, yi, zi,        nx, ny, nz);
  /* [xyz]t = [xyz]i rotated theta around [xyz]u */
  rotate  (xt,  yt,  zt, xi, yi, zi, theta, nx, ny, nz);
  /* [xyz]o = [xyz]t rotated phi around n[xyz] */
  rotate (*xo, *yo, *zo, xt, yt, zt, phi, xu,  yu,  zu);

  /* Go back to local coordinate system */
  tmp = coords_set(*xo, *yo, *zo);
  tmp = rot_apply(A, tmp);
  coords_get(tmp, &*xo, &*yo, &*zo);
}
/* randvec_target_rect_angular */

/*******************************************************************************
 * randvec_target_rect_real: Choose random direction towards target at (xi,yi,zi)
 * with given dimension height x width (in meters !).
 *
 * Local emission coordinate is taken into account and corrected for 'order' times.
 * (See remarks posted to mcstas-users by George Apostolopoulus <gapost@ipta.demokritos.gr>)
 *
 * If height or width is zero, choose random direction in full 4PI, no target.
 *
 * Traditionally, this routine had the name randvec_target_rect - this is now a
 * a define (see mcstas-r.h) pointing here. If you use the old rouine, you are NOT
 * taking the local emmission coordinate into account.
*******************************************************************************/
void _randvec_target_rect_real(double *xo, double *yo, double *zo, double *solid_angle,
        double xi, double yi, double zi,
        double width, double height, Rotation A,
        double lx, double ly, double lz, int order,
        _class_particle* _particle)
{
  double dx, dy, dist, dist_p, nx, ny, nz, mx, my, mz, n_norm, m_norm;
  double cos_theta;
  Coords tmp;
  Rotation Ainverse;

  rot_transpose(A, Ainverse);

  if(height == 0.0 || width == 0.0)
  {
    randvec_target_circle(xo, yo, zo, solid_angle,
               xi, yi, zi, 0);
    return;
  }
  else
  {
    /* Now choose point uniformly on rectangle within width x height */
    dx = width*randpm1()/2.0;
    dy = height*randpm1()/2.0;

    /* Determine distance to target plane*/
    dist = sqrt(xi*xi + yi*yi + zi*zi);
    /* Go to global coordinate system */

    tmp = coords_set(xi, yi, zi);
    tmp = rot_apply(Ainverse, tmp);
    coords_get(tmp, &xi, &yi, &zi);

    /* Determine vector normal to trajectory axis (z) and gravity [0 1 0] */
    vec_prod(nx, ny, nz, xi, yi, zi, 0, 1, 0);

    /* This now defines the x-axis, normalize: */
    n_norm=sqrt(nx*nx + ny*ny + nz*nz);
    nx = nx/n_norm;
    ny = ny/n_norm;
    nz = nz/n_norm;

    /* Now, determine our y-axis (vertical in many cases...) */
    vec_prod(mx, my, mz, xi, yi, zi, nx, ny, nz);
    m_norm=sqrt(mx*mx + my*my + mz*mz);
    mx = mx/m_norm;
    my = my/m_norm;
    mz = mz/m_norm;

    /* Our output, random vector can now be defined by linear combination: */

    *xo = xi + dx * nx + dy * mx;
    *yo = yi + dx * ny + dy * my;
    *zo = zi + dx * nz + dy * mz;

    /* Go back to local coordinate system */
    tmp = coords_set(*xo, *yo, *zo);
    tmp = rot_apply(A, tmp);
    coords_get(tmp, &*xo, &*yo, &*zo);

    /* Go back to local coordinate system */
    tmp = coords_set(xi, yi, zi);
    tmp = rot_apply(A, tmp);
    coords_get(tmp, &xi, &yi, &zi);

    if (solid_angle) {
      /* Calculate vector from local point to remote random point */
      lx = *xo - lx;
      ly = *yo - ly;
      lz = *zo - lz;
      dist_p = sqrt(lx*lx + ly*ly + lz*lz);

      /* Adjust the 'solid angle' */
      /* 1/r^2 to the chosen point times cos(\theta) between the normal */
      /* vector of the target rectangle and direction vector of the chosen point. */
      cos_theta = (xi * lx + yi * ly + zi * lz) / (dist * dist_p);
      *solid_angle = width * height / (dist_p * dist_p);
      int counter;
      for (counter = 0; counter < order; counter++) {
        *solid_angle = *solid_angle * cos_theta;
      }
    }
  }
}
/* randvec_target_rect_real */


/* SECTION: random numbers ==================================================

  How to add a new RNG:

  - Use an rng with a manegable state vector, e.g. of lengt 4 or 7. The state
  will sit on the particle struct as a "randstate_t state[RANDSTATE_LEN]"
  - If the rng has a long state (as MT), set an empty "srandom" and initialize
  it explicitly using the appropriate define (RNG_ALG)
  - Add a seed and a random function (the transforms will be reused)
  - Write the proper defines in mccode-r.h, e.g. randstate_t and RANDSTATE_LEN,
  srandom and random.
  - Compile using -DRNG_ALG=<selector int value>

============================================================================= */


/* "Mersenne Twister", by Makoto Matsumoto and Takuji Nishimura. */
/* See http://www.math.keio.ac.jp/~matumoto/emt.html for original source. */
/*
   A C-program for MT19937, with initialization improved 2002/1/26.
   Coded by Takuji Nishimura and Makoto Matsumoto.

   Before using, initialize the state by using mt_srandom(seed)
   or init_by_array(init_key, key_length).

   Copyright (C) 1997 - 2002, Makoto Matsumoto and Takuji Nishimura,
   All rights reserved.

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:

     1. Redistributions of source code must retain the above copyright
        notice, this list of conditions and the following disclaimer.

     2. Redistributions in binary form must reproduce the above copyright
        notice, this list of conditions and the following disclaimer in the
        documentation and/or other materials provided with the distribution.

     3. The names of its contributors may not be used to endorse or promote
        products derived from this software without specific prior written
        permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
   A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
   CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
   EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
   PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
   PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
   LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
   NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.


   Any feedback is very welcome.
   http://www.math.keio.ac.jp/matumoto/emt.html
   email: matumoto@math.keio.ac.jp
*/
#include <stdio.h>
#include <stdint.h>   // for uint32_t
#include <stddef.h>   // for size_t

/* Period parameters */
#define N 624
#define M 397
#define MATRIX_A 0x9908b0dfU   /* constant vector a */
#define UPPER_MASK 0x80000000U /* most significant w-r bits */
#define LOWER_MASK 0x7fffffffU /* least significant r bits */

static uint32_t mt[N]; /* the array for the state vector  */
static int mti = N + 1; /* mti==N+1 means mt[N] is not initialized */

// Required for compatibility with common RNG interface (e.g., kiss/mt polymorphism)
void mt_srandom_empty(void) {}

// Initializes mt[N] with a seed
void mt_srandom(uint32_t seed) {
    mt[0] = seed;
    for (mti = 1; mti < N; mti++) {
        mt[mti] = 1812433253U * (mt[mti-1] ^ (mt[mti-1] >> 30)) + mti;
        /* See Knuth TAOCP Vol2. 3rd Ed. P.106 for multiplier. */
        /* In the previous versions, MSBs of the seed affect   */
        /* only MSBs of the array mt[].                        */
        /* 2002/01/09 modified by Makoto Matsumoto             */
        mt[mti] &= 0xffffffffU;
        /* for >32 bit machines */
    }
}
/* Initialize by an array with array-length.
   Init_key is the array for initializing keys.
   key_length is its length. */
void init_by_array(uint32_t init_key[], size_t key_length) {
    size_t i = 1, j = 0, k;
    mt_srandom(19650218U);
    k = (N > key_length ? N : key_length);
    for (; k; k--) {
        mt[i] = (mt[i] ^ ((mt[i-1] ^ (mt[i-1] >> 30)) * 1664525U))
              + init_key[j] + (uint32_t)j;
        mt[i] &= 0xffffffffU;
        i++; j++;
        if (i >= N) { mt[0] = mt[N - 1]; i = 1; }
        if (j >= key_length) j = 0;
    }
    for (k = N - 1; k; k--) {
        mt[i] = (mt[i] ^ ((mt[i-1] ^ (mt[i-1] >> 30)) * 1566083941U))
              - (uint32_t)i;
        mt[i] &= 0xffffffffU;
        i++;
        if (i >= N) { mt[0] = mt[N - 1]; i = 1; }
    }
    mt[0] = 0x80000000U; /* MSB is 1; ensuring non-zero initial array */
}

// Generates a random number on [0, 0xffffffff]-interval
uint32_t mt_random(void) {
    uint32_t y;
    static const uint32_t mag01[2] = { 0x0U, MATRIX_A };
    /* mag01[x] = x * MATRIX_A  for x=0,1 */

    if (mti >= N) { /* generate N words at one time */
        int kk;

        if (mti == N + 1)   /* if mt_srandom() has not been called, */ 
            mt_srandom(5489U);  /* a default initial seed is used */

        for (kk = 0; kk < N - M; kk++) {
            y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
            mt[kk] = mt[kk + M] ^ (y >> 1) ^ mag01[y & 0x1U];
        }
        for (; kk < N - 1; kk++) {
            y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
            mt[kk] = mt[kk + (M - N)] ^ (y >> 1) ^ mag01[y & 0x1U];
        }
        y = (mt[N - 1] & UPPER_MASK) | (mt[0] & LOWER_MASK);
        mt[N - 1] = mt[M - 1] ^ (y >> 1) ^ mag01[y & 0x1U];

        mti = 0;
    }

    y = mt[mti++];

    /* Tempering */
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680U;
    y ^= (y << 15) & 0xefc60000U;
    y ^= (y >> 18);

    return y;
}
#undef N
#undef M
#undef MATRIX_A
#undef UPPER_MASK
#undef LOWER_MASK
/* End of "Mersenne Twister". */


/*
KISS

 From: http://www.helsbreth.org/random/rng_kiss.html
 Scott Nelson 1999

 Based on Marsaglia's KISS or (KISS+SWB) <http://www.cs.yorku.ca/~oz/marsaglia-
rng.html>

 KISS - Keep it Simple Stupid PRNG

 the idea is to use simple, fast, individually promising
 generators to get a composite that will be fast, easy to code
 have a very long period and pass all the tests put to it.
 The three components of KISS are
        x(n)=a*x(n-1)+1 mod 2^32
        y(n)=y(n-1)(I+L^13)(I+R^17)(I+L^5),
        z(n)=2*z(n-1)+z(n-2) +carry mod 2^32
 The y's are a shift register sequence on 32bit binary vectors
 period 2^32-1;
 The z's are a simple multiply-with-carry sequence with period
 2^63+2^32-1.  The period of KISS is thus
      2^32*(2^32-1)*(2^63+2^32-1) > 2^127

 In 2025 adapted for consistent 64-bit behavior across platforms.
*/

/* the KISS state is stored as a vector of 7 uint64_t        */
/*   0  1  2  3  4      5  6   */
/* [ x, y, z, w, carry, k, m ] */

uint64_t *kiss_srandom(uint64_t state[7], uint64_t seed) {
    if (seed == 0) seed = 1ull;
    state[0] = seed | 1ull; // x
    state[1] = seed | 2ull; // y
    state[2] = seed | 4ull; // z
    state[3] = seed | 8ull; // w
    state[4] = 0ull;        // carry
    state[5] = 0ull;        // k
    state[6] = 0ull;        // m
    return state;
}

uint64_t kiss_random(uint64_t state[7]) {
    // Linear congruential generator
    state[0] = state[0] * 69069ull + 1ull;

    // Xorshift
    state[1] ^= state[1] << 13ull;
    state[1] ^= state[1] >> 17ull;
    state[1] ^= state[1] << 5ull;

    // Multiply-with-carry
    state[5] = (state[2] >> 2ull) + (state[3] >> 3ull) + (state[4] >> 2ull);
    state[6] = state[3] + state[3] + state[2] + state[4];
    state[2] = state[3];
    state[3] = state[6];
    state[4] = state[5] >> 62ull;  // Top bit of carry (adjusted for 64-bit)

    return state[0] + state[1] + state[3];
}
/* end of "KISS" rng */


/* FAST KISS in another implementation (Hundt) */

//////////////////////////////////////////////////////////////////////////////
// fast keep it simple stupid generator
//////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Thomas Mueller hash for initialization of rngs
// http://stackoverflow.com/questions/664014/
//        what-integer-hash-function-are-good-that-accepts-an-integer-hash-key
//////////////////////////////////////////////////////////////////////////////
randstate_t _hash(randstate_t x) {
  x = ((x >> 16) ^ x) * (randstate_t)0x45d9f3b;
  x = ((x >> 16) ^ x) * (randstate_t)0x45d9f3b;
  x = ((x >> 16) ^ x);
  return x;
}


// SECTION: random number transforms ==========================================



// generate a random number from normal law
double _randnorm(randstate_t* state)
{
  static double v1, v2, s; /* removing static breaks comparison with McStas <= 2.5 */
  static int phase = 0;
  double X, u1, u2;

  if(phase == 0)
  {
    do
    {
      u1 = _rand01(state);
      u2 = _rand01(state);
      v1 = 2*u1 - 1;
      v2 = 2*u2 - 1;
      s = v1*v1 + v2*v2;
    } while(s >= 1 || s == 0);

    X = v1*sqrt(-2*log(s)/s);
  }
  else
  {
    X = v2*sqrt(-2*log(s)/s);
  }

  phase = 1 - phase;
  return X;
}
// another one
double _randnorm2(randstate_t* state) {
  double x, y, r;
  do {
      x = 2.0 * _rand01(state) - 1.0;
      y = 2.0 * _rand01(state) - 1.0;
      r = x*x + y*y;
  } while (r == 0.0 || r >= 1.0);
  return x * sqrt((-2.0 * log(r)) / r);
}

// Generate a random number from -1 to 1 with triangle distribution
double _randtriangle(randstate_t* state) {
	double randnum = _rand01(state);
	if (randnum>0.5) return(1-sqrt(2*(randnum-0.5)));
	else return(sqrt(2*randnum)-1);
}
double _rand01(randstate_t* state) {
	double randnum;
	randnum = (double) _random();
  // TODO: can we mult instead of div?
	randnum /= (double) MC_RAND_MAX + 1;
	return randnum;
}
double _rand01_opague(void* opague_state) {
	randstate_t* state = (randstate_t*)opague_state;
	// Following lines exactly like in _rand01 just above (repeated to
	// avoid another layer of indirection):
	double randnum;
	randnum = (double) _random();
	// TODO: can we mult instead of div?
	randnum /= (double) MC_RAND_MAX + 1;
	return randnum;
}
// Return a random number between 1 and -1
double _randpm1(randstate_t* state) {
	double randnum;
	randnum = (double) _random();
	randnum /= ((double) MC_RAND_MAX + 1) / 2;
	randnum -= 1;
	return randnum;
}
// Return a random number between 0 and max.
double _rand0max(double max, randstate_t* state) {
	double randnum;
	randnum = (double) _random();
	randnum /= ((double) MC_RAND_MAX + 1) / max;
	return randnum;
}
// Return a random number between min and max.
double _randminmax(double min, double max, randstate_t* state) {
	return _rand0max(max - min, state) + min;
}


/* SECTION: main and signal handlers ======================================== */

/*******************************************************************************
* mchelp: displays instrument executable help with possible options
*******************************************************************************/
static void
mchelp(char *pgmname)
{
  int i;

  fprintf(stderr, "%s (%s) instrument simulation, generated with " MCCODE_STRING " (" MCCODE_DATE ")\n", instrument_name, instrument_source);
  fprintf(stderr, "Usage: %s [options] [parm=value ...]\n", pgmname);
  fprintf(stderr,
"Options are:\n"
"  -s SEED   --seed=SEED      Set random seed (must be != 0)\n"
"  -n COUNT  --ncount=COUNT   Set number of particles to simulate.\n"
"  -d DIR    --dir=DIR        Put all data files in directory DIR.\n"
"  -a        --append         Append data files to those in directory DIR.\n"	  
"  -t        --trace          Enable trace of " MCCODE_PARTICLE "s through instrument.\n"
"                             (Use -t=2 or --trace=2 for modernised mcdisplay rendering)\n"
"  -g        --gravitation    Enable gravitation for all trajectories.\n"
"  --no-output-files          Do not write any data files.\n"
"  -h        --help           Show this help message.\n"
"  -i        --info           Detailed instrument information.\n"
"  --list-parameters          Print the instrument parameters to standard out\n"
"  -y        --yes            Assume default values for parameters not given\n"
"  --meta-list                Print names of components which defined metadata\n"
"  --meta-defined COMP[:NAME] Print component defined metadata names, or (0,1) if NAME provided\n"
"  --meta-type COMP:NAME      Print metadata format type specified in definition\n"
"  --meta-data COMP:NAME      Print the metadata text\n"
"  --source                   Show the instrument code which was compiled.\n"
#ifdef OPENACC
"\n"
"  --vecsize                  OpenACC vector-size (default: 128)\n"
"  --numgangs                 Number of OpenACC gangs (default: 7813)\n"
"  --gpu_innerloop            Maximum rays to process pr. OpenACC \n"
"                             kernel run (default: 2147483647)\n"
"\n"
#endif
"\n"
"  --bufsiz                   Monitor_nD list/buffer-size (default: 1000000)\n"
"  --format=FORMAT            Output data files using FORMAT="
   FLAVOR_UPPER
#ifdef USE_NEXUS
   " NEXUS\n"
"  --IDF                      Embed an xml-formatted IDF instrument definition\n"
"                             in the NeXus file (if existent in .)\n\n"
#else
"\n\n"
#endif
);
#ifdef USE_MPI
  fprintf(stderr,
  "This instrument has been compiled with MPI support.\n  Use 'mpirun %s [options] [parm=value ...]'.\n", pgmname);
#endif
#ifdef OPENACC
  fprintf(stderr,
  "This instrument has been compiled with NVIDIA GPU support through OpenACC.\n  Running on systems without such devices will lead to segfaults.\nFurter, fprintf, sprintf and printf have been removed from any component TRACE.\n");
#endif

  if(numipar > 0)
  {
    fprintf(stderr, "Instrument parameters are:\n");
    for(i = 0; i < numipar; i++)
      if (mcinputtable[i].val && strlen(mcinputtable[i].val))
        fprintf(stderr, "  %-16s(%s) [default='%s']\n", mcinputtable[i].name,
        (*mcinputtypes[mcinputtable[i].type].parminfo)(mcinputtable[i].name),
        mcinputtable[i].val);
      else
        fprintf(stderr, "  %-16s(%s)\n", mcinputtable[i].name,
        (*mcinputtypes[mcinputtable[i].type].parminfo)(mcinputtable[i].name));
  }

#ifndef NOSIGNALS
  fprintf(stderr, "Known signals are: "
#ifdef SIGUSR1
  "USR1 (status) "
#endif
#ifdef SIGUSR2
  "USR2 (save) "
#endif
#ifdef SIGBREAK
  "BREAK (save) "
#endif
#ifdef SIGTERM
  "TERM (save and exit)"
#endif
  "\n");
#endif /* !NOSIGNALS */
} /* mchelp */


/* mcshowhelp: show help and exit with 0 */
static void
mcshowhelp(char *pgmname)
{
  mchelp(pgmname);
  exit(0);
}

/* mcusage: display usage when error in input arguments and exit with 1 */
static void
mcusage(char *pgmname)
{
  fprintf(stderr, "Error: incorrect command line arguments\n");
  mchelp(pgmname);
  exit(1);
}

/* mcenabletrace: enable trace/mcdisplay or error if requires recompile */
static void
mcenabletrace(int mode)
{
 if(traceenabled) {
  mcdotrace = mode;
  #pragma acc update device ( mcdotrace )
 } else {
   if (mode>0) {
     fprintf(stderr,
	     "Error: trace not enabled (mcenabletrace)\n"
	     "Please re-run the " MCCODE_NAME " compiler "
	     "with the --trace option, or rerun the\n"
	     "C compiler with the MC_TRACE_ENABLED macro defined.\n");
     exit(1);
   }
 }
}

/*******************************************************************************
* mcreadparams: request parameters from the prompt (or use default)
*******************************************************************************/
void
mcreadparams(void)
{
  int i,j,status;
  static char buf[CHAR_BUF_LENGTH];
  char *p;
  int len;

  MPI_MASTER(printf("Instrument parameters for %s (%s)\n",
                    instrument_name, instrument_source));

  for(i = 0; mcinputtable[i].name != 0; i++)
  {
    do
    {
      MPI_MASTER(
                 if (mcinputtable[i].val && strlen(mcinputtable[i].val))
                   printf("Set value of instrument parameter %s (%s) [default='%s']:\n",
                          mcinputtable[i].name,
                          (*mcinputtypes[mcinputtable[i].type].parminfo)
                          (mcinputtable[i].name), mcinputtable[i].val);
                 else
                   printf("Set value of instrument parameter %s (%s):\n",
                          mcinputtable[i].name,
                          (*mcinputtypes[mcinputtable[i].type].parminfo)
                          (mcinputtable[i].name));
                 fflush(stdout);
                 );
#ifdef USE_MPI
      if(mpi_node_rank == mpi_node_root)
        {
          p = fgets(buf, CHAR_BUF_LENGTH, stdin);
          if(p == NULL)
            {
              fprintf(stderr, "Error: empty input for paramater %s (mcreadparams)\n", mcinputtable[i].name);
              exit(1);
            }
        }
      else
        p = buf;
      MPI_Bcast(buf, CHAR_BUF_LENGTH, MPI_CHAR, mpi_node_root, MPI_COMM_WORLD);
#else /* !USE_MPI */
      p = fgets(buf, CHAR_BUF_LENGTH, stdin);
      if(p == NULL)
        {
          fprintf(stderr, "Error: empty input for paramater %s (mcreadparams)\n", mcinputtable[i].name);
          exit(1);
        }
#endif /* USE_MPI */
      len = strlen(buf);
      if (!len || (len == 1 && (buf[0] == '\n' || buf[0] == '\r')))
      {
        if (mcinputtable[i].val && strlen(mcinputtable[i].val)) {
          snprintf(buf, CHAR_BUF_LENGTH, "%s", mcinputtable[i].val);  /* use default value */
          len = strlen(buf);
        }
      }
      for(j = 0; j < 2; j++)
      {
        if(len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        {
          len--;
          buf[len] = '\0';
        }
      }

      status = (*mcinputtypes[mcinputtable[i].type].getparm)
                   (buf, mcinputtable[i].par);
      if(!status)
      {
        (*mcinputtypes[mcinputtable[i].type].error)(mcinputtable[i].name, buf);
        if (!mcinputtable[i].val || strlen(mcinputtable[i].val)) {
          fprintf(stderr, "       Change %s default value in instrument definition.\n", mcinputtable[i].name);
          exit(1);
        }
      }
    } while(!status);
  }
} /* mcreadparams */

/*******************************************************************************
* mcparseoptions: parse command line arguments (options, parameters)
*******************************************************************************/
void
mcparseoptions(int argc, char *argv[])
{
  int i, j;
  char *p;
  int paramset = 0, *paramsetarray;
  char *usedir=NULL;

  /* Add one to numipar to avoid allocating zero size memory block. */
  paramsetarray = (int*)malloc((numipar + 1)*sizeof(*paramsetarray));
  if(paramsetarray == NULL)
  {
    fprintf(stderr, "Error: insufficient memory (mcparseoptions)\n");
    exit(1);
  }
  for(j = 0; j < numipar; j++)
    {
      paramsetarray[j] = 0;
      if (mcinputtable[j].val != NULL && strlen(mcinputtable[j].val))
      {
        int  status;
        char buf[CHAR_BUF_LENGTH];
        snprintf(buf, CHAR_BUF_LENGTH, "%s", mcinputtable[j].val);
        status = (*mcinputtypes[mcinputtable[j].type].getparm)
                   (buf, mcinputtable[j].par);
        if(!status) fprintf(stderr, "Invalid '%s' default value %s in instrument definition (mcparseoptions)\n", mcinputtable[j].name, buf);
        else paramsetarray[j] = 1;
      } else {
        (*mcinputtypes[mcinputtable[j].type].getparm)
          (NULL, mcinputtable[j].par);
        paramsetarray[j] = 0;
      }
    }
  for(i = 1; i < argc; i++)
  {
    if(!strcmp("-s", argv[i]) && (i + 1) < argc)
      mcsetseed(argv[++i]);
    else if(!strncmp("-s", argv[i], 2))
      mcsetseed(&argv[i][2]);
    else if(!strcmp("--seed", argv[i]) && (i + 1) < argc)
      mcsetseed(argv[++i]);
    else if(!strncmp("--seed=", argv[i], 7))
      mcsetseed(&argv[i][7]);
    else if(!strcmp("-n", argv[i]) && (i + 1) < argc)
      mcsetn_arg(argv[++i]);
    else if(!strncmp("-n", argv[i], 2))
      mcsetn_arg(&argv[i][2]);
    else if(!strcmp("--ncount", argv[i]) && (i + 1) < argc)
      mcsetn_arg(argv[++i]);
    else if(!strncmp("--ncount=", argv[i], 9))
      mcsetn_arg(&argv[i][9]);
    else if(!strcmp("-d", argv[i]) && (i + 1) < argc)
      usedir=argv[++i];  /* will create directory after parsing all arguments (end of this function) */
    else if(!strncmp("-d", argv[i], 2))
      usedir=&argv[i][2];
    else if(!strcmp("--dir", argv[i]) && (i + 1) < argc)
      usedir=argv[++i];
    else if(!strncmp("-a", argv[i], 2))
      mcappend = 1;
    else if(!strcmp("--append", argv[i]))
      mcappend = 1;
    else if(!strncmp("--dir=", argv[i], 6))
      usedir=&argv[i][6];
    else if(!strcmp("-h", argv[i]))
      mcshowhelp(argv[0]);
    else if(!strcmp("--help", argv[i]) || !strcmp("--version", argv[i]))
      mcshowhelp(argv[0]);
    else if(!strcmp("-i", argv[i])) {
      mcformat=FLAVOR_UPPER;
      mcinfo();
    }
    else if(!strcmp("--info", argv[i]))
      mcinfo();
    else if (!strcmp("--list-parameters", argv[i]))
      mcparameterinfo();
    else if (!strcmp("--meta-list", argv[i]) && ((i+1) >= argc || argv[i+1][0] == '-')){
      //printf("Components with metadata defined:\n");
      exit(metadata_table_print_all_components(num_metadata, metadata_table) == 0);
    }
    else if (!strcmp("--meta-defined", argv[i]) && (i+1) < argc){
      exit(metadata_table_print_component_keys(num_metadata, metadata_table, argv[i+1]) == 0);
    }
    else if (!strcmp("--meta-type", argv[i]) && (i+1) < argc){
      char * literal_type = metadata_table_type(num_metadata, metadata_table, argv[i+1]);
      if (literal_type == NULL) exit(1);
      printf("%s\n", literal_type);
      exit(0);
    }
    else if (!strcmp("--meta-data", argv[i]) && (i+1) < argc){
      char * literal = metadata_table_literal(num_metadata, metadata_table, argv[i+1]);
      if (literal == NULL) exit(1);
      printf("%s\n", literal);
      exit(0);
    }
    else if(!strncmp("--trace=", argv[i], 8)) {
      mcenabletrace(atoi(&argv[i][8]));
    } else if(!strncmp("-t=", argv[i], 3) || !strcmp("--verbose", argv[i])) {
      mcenabletrace(atoi(&argv[i][3]));
    } else if(!strcmp("-t", argv[i]))
      mcenabletrace(1);
    else if(!strcmp("--trace", argv[i]) || !strcmp("--verbose", argv[i]))
      mcenabletrace(1);
    else if(!strcmp("--gravitation", argv[i]))
      mcgravitation = 1;
    else if(!strcmp("-g", argv[i]))
      mcgravitation = 1;
    else if(!strcmp("--yes", argv[i]))
      mcusedefaults = 1;
    else if(!strcmp("-y", argv[i]))
      mcusedefaults = 1;
    else if(!strncmp("--format=", argv[i], 9)) {
      mcformat=&argv[i][9];
    }
    else if(!strcmp("--format", argv[i]) && (i + 1) < argc) {
      mcformat=argv[++i];
    }
#ifdef USE_NEXUS
    else if(!strcmp("--IDF", argv[i])) {
      mcnexus_embed_idf = 1;
    }
#endif
    else if(!strncmp("--vecsize=", argv[i], 10)) {
      vecsize=atoi(&argv[i][10]);
    }    
    else if(!strcmp("--vecsize", argv[i]) && (i + 1) < argc) {
      vecsize=atoi(argv[++i]);
    }
    else if(!strncmp("--bufsiz=", argv[i], 9)) {
      MONND_BUFSIZ=atoi(&argv[i][9]);
    }
    else if(!strcmp("--bufsiz", argv[i]) && (i + 1) < argc) {
      MONND_BUFSIZ=atoi(argv[++i]);
    }
    else if(!strncmp("--numgangs=", argv[i], 11)) {
      numgangs=atoi(&argv[i][11]);
    }
    else if(!strcmp("--numgangs", argv[i]) && (i + 1) < argc) {
      numgangs=atoi(argv[++i]);
    }
    else if(!strncmp("--gpu_innerloop=", argv[i], 16)) {
      gpu_innerloop=(unsigned long long)strtod(&argv[i][16], NULL);
    }
    else if(!strcmp("--gpu_innerloop", argv[i]) && (i + 1) < argc) {
      gpu_innerloop=(unsigned long long)strtod(argv[++i], NULL);
    }

    else if(!strcmp("--no-output-files", argv[i]))
      mcdisable_output_files = 1;
    else if(!strcmp("--source", argv[i])) {
      printf("/* Source code %s from %s: */\n"
        "/******************************************************************************/\n"
        "%s\n"
        "/******************************************************************************/\n"
        "/* End of source code %s from %s */\n",
        instrument_name, instrument_source, instrument_code,
        instrument_name, instrument_source);
      exit(1);
    }
    else if(argv[i][0] != '-' && (p = strchr(argv[i], '=')) != NULL)
    {
      *p++ = '\0';

      for(j = 0; j < numipar; j++)
        if(!strcmp(mcinputtable[j].name, argv[i]))
        {
          int status;
          status = (*mcinputtypes[mcinputtable[j].type].getparm)(p,
                        mcinputtable[j].par);
          if(!status || !strlen(p))
          {
            (*mcinputtypes[mcinputtable[j].type].error)
              (mcinputtable[j].name, p);
            exit(1);
          }
          paramsetarray[j] = 1;
          paramset = 1;
          break;
        }
      if(j == numipar)
      {                                /* Unrecognized parameter name */
        fprintf(stderr, "Error: unrecognized parameter %s (mcparseoptions)\n", argv[i]);
        exit(1);
      }
    }
    else if(argv[i][0] == '-') {
      fprintf(stderr, "Error: unrecognized option argument %s (mcparseoptions). Ignored.\n", argv[i++]);
    }
    else {
      fprintf(stderr, "Error: unrecognized argument %s (mcparseoptions). Aborting.\n", argv[i]);
      mcusage(argv[0]);
    }
  }
  if (mcusedefaults) {
    MPI_MASTER(
     printf("Using default values for parameters not given\n");
    );
    paramset = 1; /* defaults were already set above */
  }
  if(!paramset)
    mcreadparams();                /* Prompt for parameters if not specified. */
  else
  {
    for(j = 0; j < numipar; j++)
      if(!paramsetarray[j])
      {
        fprintf(stderr, "Error: Instrument parameter %s left unset (mcparseoptions)\n",
                mcinputtable[j].name);
        exit(1);
      }
  }
  free(paramsetarray);
#ifdef OPENACC
  if (gpu_innerloop > INT_MAX) {
    MPI_MASTER(
      printf("Warning: --gpu_innerloop capped at %d (OpenACC kernel limit)\n", INT_MAX);
    );
    gpu_innerloop = INT_MAX;
  }
#endif
#ifdef USE_MPI
  if (mcdotrace) mpi_node_count=1; /* disable threading when in trace mode */
#endif
  if (usedir && strlen(usedir) && !mcdisable_output_files) mcuse_dir(usedir);
} /* mcparseoptions */

#ifndef NOSIGNALS
/*******************************************************************************
* sighandler: signal handler that makes simulation stop, and save results
*******************************************************************************/
void sighandler(int sig)
{
  /* MOD: E. Farhi, Sep 20th 2001: give more info */
  time_t t1, t0;
#define SIG_SAVE 0
#define SIG_TERM 1
#define SIG_STAT 2
#define SIG_ABRT 3

  /* one final save only: a further terminate/save signal while the final save
     runs is ignored. mpirun forwards signals, so a rank may get SIGTERM twice,
     the second one possibly in another thread while the first is saving.
     The flag is set right away to keep that window small. */
  {
    static volatile int terminating = 0;
    int term = 0, save = 0, replay = mcsig_replay;
    mcsig_replay = 0; /* only this call is the replay */
#ifdef SIGINT
    if (sig == SIGINT)   term = 1;
#endif
#ifdef SIGTERM
    if (sig == SIGTERM)  term = 1;
#endif
#ifdef SIGQUIT
    if (sig == SIGQUIT)  term = 1;
#endif
#ifdef SIGUSR2
    if (sig == SIGUSR2)  save = 1;
#endif
#ifdef SIGHUP
    if (sig == SIGHUP)   save = 1;
#endif
#ifdef SIGBREAK
    if (sig == SIGBREAK) save = 1;
#endif
    if (!replay && (term || save) && (terminating || mcsave_final)) {
      printf("\n# " MCCODE_STRING ": [pid %i] Signal %i ignored: final save in progress\n", getpid(), sig);
      return;
    }
    if (term) terminating = 1;
    if ((term || save) && mcsig_busy && !replay) { /* inside an event list write: finish it first */
      mcsig_pending = sig;
      return;
    }
  }

  printf("\n# " MCCODE_STRING ": [pid %i] Signal %i detected", getpid(), sig);
#ifdef USE_MPI
  printf(" [proc %i]", mpi_node_rank);
#endif
#if defined(SIGUSR1) && defined(SIGUSR2) && defined(SIGKILL)
  if (!strcmp(mcsig_message, "sighandler") && (sig != SIGUSR1) && (sig != SIGUSR2))
  {
    printf("\n# Fatal : unrecoverable loop ! Suicide (naughty boy).\n");
    kill(0, SIGKILL); /* kill myself if error occurs within sighandler: loops */
  }
#endif
  switch (sig) {
#ifdef SIGINT
    case SIGINT : printf(" SIGINT (interrupt from terminal, Ctrl-C)"); sig = SIG_TERM; break;
#endif
#ifdef SIGILL
    case SIGILL  : printf(" SIGILL (Illegal instruction)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGFPE
    case SIGFPE  : printf(" SIGFPE (Math Error)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGSEGV
    case SIGSEGV : printf(" SIGSEGV (Mem Error)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGTERM
    case SIGTERM : printf(" SIGTERM (Termination)"); sig = SIG_TERM; break;
#endif
#ifdef SIGABRT
    case SIGABRT : printf(" SIGABRT (Abort)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGQUIT
    case SIGQUIT : printf(" SIGQUIT (Quit from terminal)"); sig = SIG_TERM; break;
#endif
#ifdef SIGTRAP
    case SIGTRAP : printf(" SIGTRAP (Trace trap)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGPIPE
    case SIGPIPE : printf(" SIGPIPE (Broken pipe)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGUSR1
    case SIGUSR1 : printf(" SIGUSR1 (Display info)"); sig = SIG_STAT; break;
#endif
#ifdef SIGUSR2
    case SIGUSR2 : printf(" SIGUSR2 (Save simulation)"); sig = SIG_SAVE; break;
#endif
#ifdef SIGHUP
    case SIGHUP  : printf(" SIGHUP (Hangup/update)"); sig = SIG_SAVE; break;
#endif
#ifdef SIGBUS
    case SIGBUS  : printf(" SIGBUS (Bus error)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGURG
    case SIGURG  : printf(" SIGURG (Urgent socket condition)"); sig = SIG_ABRT; break;
#endif
#ifdef SIGBREAK
    case SIGBREAK: printf(" SIGBREAK (Break signal, Ctrl-Break)"); sig = SIG_SAVE; break;
#endif
    default : printf(" (look at signal list for signification)"); sig = SIG_ABRT; break;
  }
  printf("\n");
  printf("# Simulation: %s (%s) \n", instrument_name, instrument_source);
  printf("# Breakpoint: %s ", mcsig_message);
  if (strstr(mcsig_message, "Save") && (sig == SIG_SAVE))
    sig = SIG_STAT;
  SIG_MESSAGE("sighandler");
  if (mcget_ncount() == 0)
    printf("(0 %%)\n" );
  else
  {
    printf("%.2f %% (%10.1f/%10.1f)\n", 100.0*mcget_run_num()/mcget_ncount(), 1.0*mcget_run_num(), 1.0*mcget_ncount());
  }
  t0 = (time_t)mcstartdate;
  t1 = time(NULL);
  printf("# Date:      %s", ctime(&t1));
  printf("# Started:   %s", ctime(&t0));

  if (sig == SIG_STAT)
  {
    printf("# " MCCODE_STRING ": Resuming simulation (continue)\n");
    fflush(stdout);
    return;
  }
  else
  if (sig == SIG_SAVE)
  {
    printf("# " MCCODE_STRING ": Saving data and resume simulation (continue)\n");
    save(NULL);
    fflush(stdout);
    return;
  }
  else
  if (sig == SIG_TERM)
  {
    printf("# " MCCODE_STRING ": Finishing simulation (save results and exit)\n");
#if defined(USE_MPI) && defined(USE_NEXUS)
    mclist_interrupt_note();
#endif
    finally();
    exit(0);
  }
  else
  {
    fflush(stdout);
    perror("# Last I/O Error");
    printf("# " MCCODE_STRING ": Simulation stop (abort).\n");
// This portion of the signal handling only works on UNIX
#if defined(__unix__) || defined(__APPLE__)
    signal(sig, SIG_DFL); /* force to use default sighandler now */
    kill(getpid(), sig);  /* and trigger it with the current signal */
#endif
    exit(-1);
  }
#undef SIG_SAVE
#undef SIG_TERM
#undef SIG_STAT
#undef SIG_ABRT

} /* sighandler */
#endif /* !NOSIGNALS */

#ifdef NEUTRONICS
/*Main neutronics function steers the McStas calls, initializes parameters etc */
/* Only called in case NEUTRONICS = TRUE */
void neutronics_main_(float *inx, float *iny, float *inz, float *invx, float *invy, float *invz, float *intime, float *insx, float *insy, float *insz, float *inw, float *outx, float *outy, float *outz, float *outvx, float *outvy, float *outvz, float *outtime, float *outsx, float *outsy, float *outsz, float *outwgt)
{

  extern double mcnx, mcny, mcnz, mcnvx, mcnvy, mcnvz;
  extern double mcnt, mcnsx, mcnsy, mcnsz, mcnp;

  /* External code governs iteration - McStas is iterated once per call to neutronics_main. I.e. below counter must be initiancated for each call to neutronics_main*/
  mcrun_num=0;

  time_t t;
  t = (time_t)mcstartdate;
  mcstartdate = t;  /* set start date before parsing options and creating sim file */
  init();

  /* *** parse options *** */
  SIG_MESSAGE("[" __FILE__ "] main START");
  mcformat=getenv(FLAVOR_UPPER "_FORMAT") ?
           getenv(FLAVOR_UPPER "_FORMAT") : FLAVOR_UPPER;

  /* Set neutron state based on input from neutronics code */
  mcsetstate(*inx,*iny,*inz,*invx,*invy,*invz,*intime,*insx,*insy,*insz,*inw);

  /* main neutron event loop - runs only one iteration */

  //mcstas_raytrace(&mcncount); /* prior to McStas 1.12 */

  mcallowbackprop = 1; //avoid absorbtion from negative dt
  int argc=1;
  char *argv[0];
  int dummy = mccode_main(argc, argv);

  *outx =  mcnx;
  *outy =  mcny;
  *outz =  mcnz;
  *outvx =  mcnvx;
  *outvy =  mcnvy;
  *outvz =  mcnvz;
  *outtime =  mcnt;
  *outsx =  mcnsx;
  *outsy =  mcnsy;
  *outsz =  mcnsz;
  *outwgt =  mcnp;

  return;
} /* neutronics_main */

#endif /*NEUTRONICS*/

#endif /* !MCCODE_H */
/* End of file "mccode-r.c". */
#line 8182 "./Test_SX.c"
/* End of file "mccode-r.c". */

/* embedding file "mcstas-r.c" */

#line 1 "mcstas-r.c"
/*******************************************************************************
*
* McStas, neutron ray-tracing package
*         Copyright (C) 1997-2009, All rights reserved
*         Risoe National Laboratory, Roskilde, Denmark
*         Institut Laue Langevin, Grenoble, France
*
* Runtime: share/mcstas-r.c
*
* %Identification
* Written by: KN
* Date:    Aug 29, 1997
* Release: McStas X.Y
* Version: $Revision$
*
* Runtime system for McStas.
* Embedded within instrument in runtime mode.
*
* Usage: Automatically embbeded in the c code whenever required.
*
* $Id$
*
*******************************************************************************/

#ifndef MCSTAS_R_H
#include "mcstas-r.h"
#endif
#ifdef DANSE
#include "mcstas-globals.h"
#endif

/*******************************************************************************
* The I/O format definitions and functions
*******************************************************************************/

#ifndef MCSTAS_H

/*******************************************************************************
* mcsetstate: transfer parameters into global McStas variables
*******************************************************************************/
_class_particle mcsetstate(double x, double y, double z, double vx, double vy, double vz,
			   double t, double sx, double sy, double sz, double p, int mcgravitation, void *mcMagnet, int mcallowbackprop)
{
  _class_particle mcneutron;

  mcneutron.x  = x;
  mcneutron.y  = y;
  mcneutron.z  = z;
  mcneutron.vx = vx;
  mcneutron.vy = vy;
  mcneutron.vz = vz;
  mcneutron.t  = t;
  mcneutron.sx = sx;
  mcneutron.sy = sy;
  mcneutron.sz = sz;
  mcneutron.p  = p;
  mcneutron.mcgravitation = mcgravitation;
  mcneutron.mcMagnet = mcMagnet;
  mcneutron.allow_backprop = mcallowbackprop;
  mcneutron._uid       = 0;
  mcneutron._index     = 1;
  mcneutron._absorbed  = 0;
  mcneutron._restore   = 0;
  mcneutron._scattered = 0;
  mcneutron.flag_nocoordschange = 0;
  
  /* init tmp-vars - FIXME are they used? */
  mcneutron._mctmp_a = mcneutron._mctmp_b =  mcneutron._mctmp_c = 0;
  // what about mcneutron._logic ?
  mcneutron._logic.dummy=1;
  // init uservars via cogen'd-function
  particle_uservar_init(&mcneutron);

  return(mcneutron);
} /* mcsetstate */

/*******************************************************************************
* mcgetstate: get neutron parameters from particle structure
*******************************************************************************/
_class_particle mcgetstate(_class_particle mcneutron, double *x, double *y, double *z,
               double *vx, double *vy, double *vz, double *t,
               double *sx, double *sy, double *sz, double *p)
{
  *x  =  mcneutron.x;
  *y  =  mcneutron.y;
  *z  =  mcneutron.z;
  *vx =  mcneutron.vx;
  *vy =  mcneutron.vy;
  *vz =  mcneutron.vz;
  *t  =  mcneutron.t;
  *sx =  mcneutron.sx;
  *sy =  mcneutron.sy;
  *sz =  mcneutron.sz;
  *p  =  mcneutron.p;

  return(mcneutron);
} /* mcgetstate */

/*******************************************************************************
* SCATTER_func: provides function to SCATTER from within libaries
*******************************************************************************/
void SCATTER_func(_class_particle *_particle) {
  if(mcdotrace) {
    printf("SCATTER: %g, %g, %g, %g, %g, %g, %g, %g, %g, %g, %g\n", 
           _particle->x,_particle->y,_particle->z,
           _particle->vx,_particle->vy,_particle->vz,
		   _particle->t,
		   _particle->sx,_particle->sy,_particle->sz,
		   _particle->p);
  }
  if (!_particle->_absorbed) _particle->_scattered++;
}  /* SCATTER_func */

/*******************************************************************************
* mcgenstate: set default neutron parameters
*******************************************************************************/
// Moved to generated code
/* #pragma acc routine seq */
/* _class_particle mcgenstate(void) */
/* { */
/*   return(mcsetstate(0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, mcgravitation, mcMagnet, mcallowbackprop)); */
/* } */

/*******************************************************************************
* mccoordschanges: old style rotation routine rot -> (x y z) ,(vx vy vz),(sx,sy,sz)
*******************************************************************************/
void
mccoordschanges(Coords a, Rotation t, double *x, double *y, double *z,
               double *vx, double *vy, double *vz, double *sx, double *sy, double *sz)
{
  Coords b, c;

  b.x = *x;
  b.y = *y;
  b.z = *z;
  c = rot_apply(t, b);
  b = coords_add(c, a);
  *x = b.x;
  *y = b.y;
  *z = b.z;

  if ( (vz && vy  && vx) && (*vz != 0.0 || *vx != 0.0 || *vy != 0.0) )
    mccoordschange_polarisation(t, vx, vy, vz);

  if ( (sz && sy  && sx) && (*sz != 0.0 || *sx != 0.0 || *sy != 0.0) )
    mccoordschange_polarisation(t, sx, sy, sz);

}

/* intersection routines ==================================================== */

/*******************************************************************************
* inside_rectangle: Check if (x,y) is inside rectangle (xwidth, yheight)
* return 0 if outside and 1 if inside
*******************************************************************************/
int inside_rectangle(double x, double y, double xwidth, double yheight)
{
  if (x>-xwidth/2 && x<xwidth/2 && y>-yheight/2 && y<yheight/2)
    return 1;
  else
    return 0;
}

/*******************************************************************************
 * box_intersect: compute time intersection with a box
 * returns 0 when no intersection is found
 *      or 1 in case of intersection with resulting times dt_in and dt_out
 * This function written by Stine Nyborg, 1999.
 *******************************************************************************/
int box_intersect(double *dt_in, double *dt_out,
                  double x, double y, double z,
                  double vx, double vy, double vz,
                  double dx, double dy, double dz)
{
  double x_in, y_in, z_in, tt, t[6], a, b;
  int i, count, s;

      /* Calculate intersection time for each of the six box surface planes
       *  If the box surface plane is not hit, the result is zero.*/

  if(vx != 0)
   {
    tt = -(dx/2 + x)/vx;
    y_in = y + tt*vy;
    z_in = z + tt*vz;
    if( y_in > -dy/2 && y_in < dy/2 && z_in > -dz/2 && z_in < dz/2)
      t[0] = tt;
    else
      t[0] = 0;

    tt = (dx/2 - x)/vx;
    y_in = y + tt*vy;
    z_in = z + tt*vz;
    if( y_in > -dy/2 && y_in < dy/2 && z_in > -dz/2 && z_in < dz/2)
      t[1] = tt;
    else
      t[1] = 0;
   }
  else
    t[0] = t[1] = 0;

  if(vy != 0)
   {
    tt = -(dy/2 + y)/vy;
    x_in = x + tt*vx;
    z_in = z + tt*vz;
    if( x_in > -dx/2 && x_in < dx/2 && z_in > -dz/2 && z_in < dz/2)
      t[2] = tt;
    else
      t[2] = 0;

    tt = (dy/2 - y)/vy;
    x_in = x + tt*vx;
    z_in = z + tt*vz;
    if( x_in > -dx/2 && x_in < dx/2 && z_in > -dz/2 && z_in < dz/2)
      t[3] = tt;
    else
      t[3] = 0;
   }
  else
    t[2] = t[3] = 0;

  if(vz != 0)
   {
    tt = -(dz/2 + z)/vz;
    x_in = x + tt*vx;
    y_in = y + tt*vy;
    if( x_in > -dx/2 && x_in < dx/2 && y_in > -dy/2 && y_in < dy/2)
      t[4] = tt;
    else
      t[4] = 0;

    tt = (dz/2 - z)/vz;
    x_in = x + tt*vx;
    y_in = y + tt*vy;
    if( x_in > -dx/2 && x_in < dx/2 && y_in > -dy/2 && y_in < dy/2)
      t[5] = tt;
    else
      t[5] = 0;
   }
  else
    t[4] = t[5] = 0;

  /* The intersection is evaluated and *dt_in and *dt_out are assigned */

  a = b = s = 0;
  count = 0;

  for( i = 0; i < 6; i = i + 1 )
    if( t[i] == 0 )
      s = s+1;
    else if( count == 0 )
    {
      a = t[i];
      count = 1;
    }
    else
    {
      b = t[i];
      count = 2;
    }

  if ( a == 0 && b == 0 )
    return 0;
  else if( a < b )
  {
    *dt_in = a;
    *dt_out = b;
    return 1;
  }
  else
  {
    *dt_in = b;
    *dt_out = a;
    return 1;
  }

} /* box_intersect */

/*******************************************************************************
 * cylinder_intersect: compute intersection with a cylinder
 * returns 0 when no intersection is found
 *      or 2/4/8/16 bits depending on intersection,
 *     and resulting times t0 and t1
 * Written by: EM,NB,ABA 4.2.98
  *******************************************************************************/
int cylinder_intersect(double *t0, double *t1, double x, double y, double z,
                   double vx, double vy, double vz, double r, double h)
{
  double D, t_in, t_out, y_in, y_out;
  int ret=1;

  D = (2*vx*x + 2*vz*z)*(2*vx*x + 2*vz*z)
    - 4*(vx*vx + vz*vz)*(x*x + z*z - r*r);

  if (D>=0)
  {
    if (vz*vz + vx*vx) {
      t_in  = (-(2*vz*z + 2*vx*x) - sqrt(D))/(2*(vz*vz + vx*vx));
      t_out = (-(2*vz*z + 2*vx*x) + sqrt(D))/(2*(vz*vz + vx*vx));
    } else if (vy) { /* trajectory parallel to cylinder axis */
      t_in = (-h/2-y)/vy;
      t_out = (h/2-y)/vy;
      if (t_in>t_out){
        double tmp=t_in;
        t_in=t_out;t_out=tmp;
      }
    } else return 0;
    y_in = vy*t_in + y;
    y_out =vy*t_out + y;

    if ( (y_in > h/2 && y_out > h/2) || (y_in < -h/2 && y_out < -h/2) )
      return 0;
    else
    {
      if (y_in > h/2)
        { t_in = ((h/2)-y)/vy; ret += 2; }
      else if (y_in < -h/2)
        { t_in = ((-h/2)-y)/vy; ret += 4; }
      if (y_out > h/2)
        { t_out = ((h/2)-y)/vy; ret += 8; }
      else if (y_out < -h/2)
        { t_out = ((-h/2)-y)/vy; ret += 16; }
    }
    *t0 = t_in;
    *t1 = t_out;
    return ret;
  }
  else
  {
    *t0 = *t1 = 0;
    return 0;
  }
} /* cylinder_intersect */


/*******************************************************************************
 * sphere_intersect: Calculate intersection between a line and a sphere.
 * returns 0 when no intersection is found
 *      or 1 in case of intersection with resulting times t0 and t1
 *******************************************************************************/
int sphere_intersect(double *t0, double *t1, double x, double y, double z,
                 double vx, double vy, double vz, double r)
{
  double A, B, C, D, v;

  v = sqrt(vx*vx + vy*vy + vz*vz);
  A = v*v;
  B = 2*(x*vx + y*vy + z*vz);
  C = x*x + y*y + z*z - r*r;
  D = B*B - 4*A*C;
  if(D < 0)
    return 0;
  D = sqrt(D);
  *t0 = (-B - D) / (2*A);
  *t1 = (-B + D) / (2*A);
  return 1;
} /* sphere_intersect */

/*******************************************************************************
 * plane_intersect: Calculate intersection between a plane and a line.
 * returns 0 when no intersection is found (i.e. line is parallel to the plane)
 * returns 1 or -1 when intersection time is positive and negative respectively
 *******************************************************************************/
int plane_intersect(double *t, double x, double y, double z,
                 double vx, double vy, double vz, double nx, double ny, double nz, double wx, double wy, double wz)
{
  double s;
  if (fabs(s=scalar_prod(nx,ny,nz,vx,vy,vz))<FLT_EPSILON) return 0;
  *t = - scalar_prod(nx,ny,nz,x-wx,y-wy,z-wz)/s;
  if (*t<0) return -1;
  else return 1;
} /* plane_intersect */

#endif /* !MCSTAS_H */
#line 8563 "./Test_SX.c"
/* End of file "mcstas-r.c". */


/* *****************************************************************************
* Start of instrument 'Test_SX' generated code
***************************************************************************** */

#ifdef MC_TRACE_ENABLED
int traceenabled = 1;
#else
int traceenabled = 0;
#endif
#define MCSTAS "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/"
int   defaultmain         = 1;
char  instrument_name[]   = "Test_SX";
char  instrument_source[] = "Test_SX.instr";
char *instrument_exe      = NULL; /* will be set to argv[0] in main */
char  instrument_code[]   = "Instrument Test_SX source code Test_SX.instr is not embedded in this executable.\n  Use --source option when running mcstas.\n";

int main(int argc, char *argv[]){return mccode_main(argc, argv);}

/* *****************************************************************************
* instrument 'Test_SX' and components DECLARE
***************************************************************************** */

/* Instrument parameters: structure and a table for the initialisation
   (Used in e.g. inputparse and I/O function (e.g. detector_out) */

struct _struct_instrument_parameters {
  MCNUM lambda;
  MCNUM dlambda;
  MCNUM L1;
  int directbeam;
  MCNUM beamstop;
  char* reflections;
  int SPLITS;
  MCNUM order;
  MCNUM inc;
  MCNUM trans;
  MCNUM omega;
};
typedef struct _struct_instrument_parameters _class_instrument_parameters;

/* instrument SPLIT and GROUP control logic */
struct instrument_logic_struct {
  long Split_SX; /* this is the SPLIT counter decremented down to 0 */
  _class_particle Split_SX_particle; /* this is the particle to duplicate */
};

struct _instrument_struct {
  char   _name[256]; /* the name of this instrument e.g. 'Test_SX' */
/* Counters per component instance */
  double counter_AbsorbProp[14]; /* absorbed events in PROP routines */
  double counter_N[14], counter_P[14], counter_P2[14]; /* event counters after each component instance */
  _class_particle _trajectory[14]; /* current trajectory for STORE/RESTORE */
/* Components position table (absolute and relative coords) */
  Coords _position_relative[14]; /* positions of all components */
  Coords _position_absolute[14];
  _class_instrument_parameters _parameters; /* instrument parameters */
  struct instrument_logic_struct logic; /* instrument logic */
} _instrument_var;
struct _instrument_struct *instrument = & _instrument_var;
#pragma acc declare create ( _instrument_var )
#pragma acc declare create ( instrument )

int numipar = 11;
struct mcinputtable_struct mcinputtable[] = {
  "lambda", &(_instrument_var._parameters.lambda), instr_type_double, "5", "",
  "dlambda", &(_instrument_var._parameters.dlambda), instr_type_double, "9.8", "",
  "L1", &(_instrument_var._parameters.L1), instr_type_double, "30", "",
  "directbeam", &(_instrument_var._parameters.directbeam), instr_type_int, "0", "",
  "beamstop", &(_instrument_var._parameters.beamstop), instr_type_double, "0", "",
  "reflections", &(_instrument_var._parameters.reflections), instr_type_string, "YBaCuO.lau", "",
  "SPLITS", &(_instrument_var._parameters.SPLITS), instr_type_int, "1", "",
  "order", &(_instrument_var._parameters.order), instr_type_double, "0", "",
  "inc", &(_instrument_var._parameters.inc), instr_type_double, "0", "",
  "trans", &(_instrument_var._parameters.trans), instr_type_double, "0.001", "",
  "omega", &(_instrument_var._parameters.omega), instr_type_double, "0", "",
  NULL, NULL, instr_type_double, ""
};

struct metadata_table_struct metadata_table[] = {
  "", "", "", ""
};
int num_metadata = 0;

/* ************************************************************************** */
/*             SHARE user declarations for all components                     */
/* ************************************************************************** */

/* Shared user declarations for all components types 'Source_gen'. */
#line 140 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp"
#line 1 "read_table-lib.h"
/*******************************************************************************
*
* McStas, neutron ray-tracing package
*         Copyright 1997-2002, All rights reserved
*         Risoe National Laboratory, Roskilde, Denmark
*         Institut Laue Langevin, Grenoble, France
*
* Library: share/read_table-lib.h
*
* %Identification
* Written by: EF
* Date: Aug 28, 2002
* Origin: ILL
* Release: McStas 1.6
* Version: $Revision$
*
* This file is to be imported by components that may read data from table files
* It handles some shared functions.
*
* This library may be used directly as an external library. It has no dependency
*
* Usage: within SHARE
* %include "read_table-lib"
*
*******************************************************************************/

#ifndef READ_TABLE_LIB_H
#define READ_TABLE_LIB_H "$Revision$"

#define READ_TABLE_STEPTOL  0.04 /* tolerancy for constant step approx */

#ifndef MC_PATHSEP_C
#ifdef WIN32
#define MC_PATHSEP_C '\\'
#define MC_PATHSEP_S "\\"
#else  /* !WIN32 */
#ifdef MAC
#define MC_PATHSEP_C ':'
#define MC_PATHSEP_S ":"
#else  /* !MAC */
#define MC_PATHSEP_C '/'
#define MC_PATHSEP_S "/"
#endif /* !MAC */
#endif /* !WIN32 */
#endif /* !MC_PATHSEP_C */

/* Compiled-in resource directory used by Open_File() when $MCSTAS/$MCXTRACE
   is not set. The code generator bakes the install location into a macro
   named after the flavour (MCSTAS or MCXTRACE, see MCCODE_LIBENV in cogen),
   so pick up MCXTRACE for McXtrace rather than the McStas default below.
   (issue #2759: direct runs of McXtrace binaries from mccode.org .deb
   packages, where $MCXTRACE is not set, could not find data/ files). */
#if !defined(MCSTAS) && defined(MCXTRACE)
#define MCSTAS MCXTRACE
#endif

#ifndef MCSTAS
#ifdef WIN32
#define MCSTAS "C:\\mcstas\\lib"
#else  /* !WIN32 */
#ifdef MAC
#define MCSTAS ":mcstas:lib" /* ToDo: What to put here? */
#else  /* !MAC */
#define MCSTAS "/usr/local/lib/mcstas"
#endif /* !MAC */
#endif /* !WIN32 */
#endif /* !MCSTAS */

#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef _MSC_EXTENSIONS
#include <strings.h>
#else
#  include <string.h>
#  define strcasecmp _stricmp
#  define strncasecmp _strnicmp
#endif

  typedef struct struct_table
  {
    char    filename[1024];
    long    filesize;
    char   *header;  /* text header, e.g. comments */
    double *data;    /* vector { x[0], y[0], ... x[n-1], y[n-1]... } */
    double  min_x;   /* min value of first column */
    double  max_x;   /* max value of first column */
    double  step_x;  /* minimal step value of first column */
    long    rows;    /* number of rows in matrix block */
    long    columns; /* number of columns in matrix block */

    long    begin;   /* start fseek index of block */
    long    end;     /* stop  fseek index of block */
    long    block_number;  /* block index. 0 is catenation of all */
    long    array_length;  /* number of elements in the t_Table array */
    char    monotonic;     /* true when 1st column/vector data is monotonic */
    char    constantstep;  /* true when 1st column/vector data has constant step */
    char    method[32];    /* interpolation method: nearest, linear */
    char    quiet;   /*output level for messages to the console 0: print all messages, 1:only print some/including errors, 2: never print anything.*/
  } t_Table;

/*maximum number of rows to rebin a table = 1M*/
enum { mcread_table_rebin_maxsize = 1000000 };

typedef struct t_Read_table_file_item {
    int ref_count;
    t_Table *table_ref;
} t_Read_table_file_item;

typedef enum enum_Read_table_file_actions {STORE,FIND,GC,REBIN}  t_Read_table_file_actions;

/* read_table-lib function prototypes */
/* ========================================================================= */

/* 'public' functions */
long     Table_Read              (t_Table *Table, char *File, long block_number);
long     Table_Read_Offset       (t_Table *Table, char *File, long block_number,
                                  long *offset, long max_lines);
long     Table_Read_Offset_Binary(t_Table *Table, char *File, char *Type,
                                  long *Offset, long Rows, long Columns);
long     Table_Rebin(t_Table *Table); /* rebin table with regular 1st column and interpolate all columns 2:end */
long     Table_Info (t_Table Table);
#pragma acc routine
double   Table_Index(t_Table Table,   long i, long j); /* get indexed value */
#pragma acc routine
double   Table_Value(t_Table Table, double X, long j); /* search X in 1st column and return interpolated value in j-column */
t_Table *Table_Read_Array(char *File, long *blocks);
void     Table_Free_Array(t_Table *Table);
long     Table_Info_Array(t_Table *Table);
int      Table_SetElement(t_Table *Table, long i, long j, double value);
long     Table_Init(t_Table *Table, long rows, long columns); /* create a Table */
#pragma acc routine
double   Table_Value2d(t_Table Table, double X, double Y);    /* same as Table_Index with non-integer indices and 2d interpolation */
MCDETECTOR Table_Write(t_Table Table, char*file, char*xl, char*yl, 
           double x1, double x2, double y1, double y2); /* write Table to disk */
void * Table_File_List_Handler(t_Read_table_file_actions action, void *item, void *item_modifier);
t_Table *Table_File_List_find(char *name, int block, int offset);
int Table_File_List_gc(t_Table *tab);
void *Table_File_List_store(t_Table *tab);

#define Table_ParseHeader(header, ...) \
  Table_ParseHeader_backend(header,__VA_ARGS__,NULL);

char **Table_ParseHeader_backend(char *header, ...);
FILE *Open_File(char *name, const char *Mode, char *path);


/* private functions */
void Table_Free(t_Table *Table);
long Table_Read_Handle(t_Table *Table, FILE *fid, long block_number, long max_lines, char *name);
static void Table_Stat(t_Table *Table);
#pragma acc routine
double Table_Interp1d(double x, double x1, double y1, double x2, double y2);
#pragma acc routine
double Table_Interp1d_nearest(double x, double x1, double y1, double x2, double y2);
#pragma acc routine
double Table_Interp2d(double x, double y, double x1, double y1, double x2, double y2,
double z11, double z12, double z21, double z22);


#endif

/* end of read_table-lib.h */
#line 1 "read_table-lib.c"
/*******************************************************************************
*
* McStas, neutron ray-tracing package
*         Copyright (C) 1997-2009, All rights reserved
*         Risoe National Laboratory, Roskilde, Denmark
*         Institut Laue Langevin, Grenoble, France
*
* Library: share/read_table-lib.c
*
* %Identification
* Written by: EF
* Date: Aug 28, 2002
* Origin: ILL
* Release: McStas CVS_090504
* Version: $Revision$
*
* This file is to be imported by components that may read data from table files
* It handles some shared functions. Embedded within instrument in runtime mode.
*
* Usage: within SHARE
* %include "read_table-lib"
*
*******************************************************************************/

#ifndef READ_TABLE_LIB_H
#include "read_table-lib.h"
#endif

#ifndef READ_TABLE_LIB_C
#define READ_TABLE_LIB_C "$Revision$"


/*******************************************************************************
 * void *Table_File_List_Handler(action, item, item_modifier)
 *   ACTION: handle file entries in the read_table-lib file list. If a file is read - it is supposed to be
 *   stored in a list such that we can avoid reading the same file many times.
 *   input  action: FIND, STORE, GC. check if file exists in the list, store an item in the list, or check if it can be garbage collected.
 *   input item: depends on the action.
 *    FIND)  item is a filename, and item_modifier is the block number
 *    STORE) item is the Table to store - item_modifier is ignored
 *    GC)    item is the Table to check. If it has a ref_count >1 then this is simply decremented.
 *   return  depends on the action
 *    FIND)  return a reference to a table+ref_count item if found - NULL otherwise. I.e. NULL means the file has not been read before and must be read again.
 *    STORE) return NULL always
 *    GC)    return NULL if no garbage collection is needed, return an adress to the t_Table which should be garbage collected. 0x1 is returned if
 *           the item is not found in the list
*******************************************************************************/
void * Table_File_List_Handler(t_Read_table_file_actions action, void *item, void *item_modifier){

    /* logic here is Read_Table should include a call to FIND. If found the return value should just be used as
     * if the table had been read from disk. If not found then read the table and STORE.
     * Table_Free should include a call to GC. If this returns non-NULL then we should proceed with freeing the memory
     * associated with the table item - otherwise only decrement the reference counter since there are more references
     * that may need it.*/

    static t_Read_table_file_item read_table_file_list[1024];  
    static int read_table_file_count=0;

    t_Read_table_file_item *tr;
    switch(action){
        case FIND:
            /*interpret data item as a filename, if it is found return a pointer to the table and increment refcount.
             * if not found return the item itself*/
            tr=read_table_file_list;
            while ( tr->table_ref!=NULL ){
                int i=*((int*) item_modifier);
                int j=*( ((int*) item_modifier)+1);
                if ( !strcmp(tr->table_ref->filename,(char *) item) &&
                        tr->table_ref->block_number==i && tr->table_ref->begin==j ){
                    tr->ref_count++;
                    return (void *) tr;
                }
                tr++;
            }
            return NULL;
        case STORE:
            /* Store a private heap copy of the table header, never the caller's
             * pointer: callers usually pass a stack-local t_Table (PowderN's
             * read_line_data, Table_Read_Array's loop variable, ...). A borrowed
             * pointer outlives that stack frame, and FIND would later compare
             * against whatever happens to occupy that stack slot - a false
             * "Reusing input file" hit returning stale, already-freed data.
             * Empty tables are not cached, and the last slot stays NULL as the
             * list terminator. */
            if (!item || !((t_Table *) item)->data) return NULL;
            if (read_table_file_count >= 1023) return NULL;
            {
              t_Table *copy = (t_Table *) malloc(sizeof(t_Table));
              if (!copy) return NULL;
              *copy = *((t_Table *) item);
              tr=&(read_table_file_list[read_table_file_count++]);
              tr->table_ref = copy;
              tr->ref_count = 1;
            }
            return NULL;
        case GC:
            /* Should this item be garbage collected (freed) - if so scratch the entry and return the address of the item - 
             * else decrement ref_count and return NULL.
             * A non-NULL return expects the item to actually be freed afterwards.*/
            tr=read_table_file_list;
            while ( tr->table_ref!=NULL ){
                if ( ((t_Table *)item)->data != NULL &&
                        tr->table_ref->data ==((t_Table *)item)->data &&
                        tr->table_ref->block_number == ((t_Table *)item)->block_number){
                    /*matching item found*/
                    if (tr->ref_count>1){
                        /*the item is found and no garbage collection needed*/
                        tr->ref_count--;
                        return NULL;
                    }else{
                        /* The item is found and the reference counter is 1.
                         * This means we should garbage collect. Move remaining list items up one slot,
                         * and return the table for garbage collection by caller*/
                        free(tr->table_ref); /* our private copy; caller frees data/header */
                        while (tr->table_ref!=NULL){
                            *tr=*(tr+1);
                            tr++;
                        }
                        read_table_file_count--;
                        return (t_Table *) item;
                    }
                }
                tr++;
            }
            /* item not found, and so should be garbage collected. This could be the case if freeing a
             * Table that has been constructed from code - not read from file. Return 0x1 to flag it for
             * collection.*/
            return (void *) 0x1 ;
        case REBIN:
            /* item is a Table whose data block has just been replaced (Table_Rebin),
             * item_modifier is its old data pointer. The cache holds its own copy of
             * the Table, so it must be told:
             *  - sole user (ref_count 1): point the cache entry at the new data, so
             *    later readers of the same file get the rebinned table. Caller frees
             *    the old data. Returns NULL.
             *  - shared (ref_count > 1): others still use the old data. Detach the
             *    caller from the entry (it now owns its new data privately) and
             *    keep the old data alive. Returns 0x1: caller must NOT free it.
             *  - not cached: returns NULL, caller frees the old data. */
            tr=read_table_file_list;
            while ( tr->table_ref!=NULL ){
                if ( item_modifier != NULL && tr->table_ref->data == (double *) item_modifier &&
                        tr->table_ref->block_number == ((t_Table *)item)->block_number){
                    if (tr->ref_count>1){
                        /* the header is shared too: give the detached Table its own */
                        t_Table *tab = (t_Table *) item;
                        if (tab->header) {
                          char *h = (char *) malloc(strlen(tab->header) + 1);
                          if (h) strcpy(h, tab->header);
                          tab->header = h;
                        }
                        tr->ref_count--;
                        return (void *) 0x1;
                    }else{
                        t_Table *entry = tr->table_ref;
                        *entry = *((t_Table *) item);
                        return NULL;
                    }
                }
                tr++;
            }
            return NULL;
    }
    /* If we arrive here, nothing worked, return NULL */
    return NULL;
}

/* Access functions to the handler*/

/********************************************
 * t_Table *Table_File_List_find(char *name, int block, int offset)
 * input name: filename to search for in the file list
 * input block: data block in the file as each file may contain more than 1 data block.
 * return a ref. to a table if it is found (you may use this pointer and skip reading the file), NULL otherwise (i.e. go ahead and read the file)
*********************************************/
t_Table *Table_File_List_find(char *name, int block, int offset){
    int vars[2]={block,offset};
    t_Read_table_file_item *item = Table_File_List_Handler(FIND,name, vars);
    if (item == NULL){
        return NULL;
    }else{
        return item->table_ref;
    }
}
/********************************************
 * int Table_File_List_gc(t_Table *tab)
 * input tab: the table to check for references.
 * return 0: no garbage collection needed
 *        1: Table's data and header (at least) should be freed.
*********************************************/
int Table_File_List_gc(t_Table *tab){
    void *rval=Table_File_List_Handler(GC,tab,0);
    if (rval==NULL) return 0;
    else return 1;
}


/*****************************************************************************
 * void *Table_File_List_store(t_Table *tab)
 * input tab: pointer to table to store.
 * return None. 
*******************************************************************************/
void *Table_File_List_store(t_Table *tab){
    return Table_File_List_Handler(STORE,tab,0);
}


/*******************************************************************************
* FILE *Open_File(char *name, char *Mode, char *path)
*   ACTION: search for a file and open it. Optionally return the opened path.
*           Searched: as given, then in the directories of the instrument file
*           and executable, and in data/ and contrib/ of the McStas/McXtrace
*           installation. Keep in sync with mccode_setup_ncrystal_search_paths()
*           in mcstas-comps/share/mccode-ncrystal-lib.c.
*   input   name:  file name from which table should be extracted
*           mode: "r", "w", "a" or any valid fopen mode
*           path:  NULL or a pointer to at least 1024 allocated chars
*   return  initialized file handle or NULL in case of error
*******************************************************************************/

  FILE *Open_File(char *File, const char *Mode, char *Path)
  {
    char path[1024];
    FILE *hfile = NULL;
    
    if (!File || File[0]=='\0')                     return(NULL);
    if (!strcmp(File,"NULL") || !strcmp(File,"0"))  return(NULL);
    
    /* search in current or full path */
    strncpy(path, File, 1024);
    hfile = fopen(path, Mode);
    if(!hfile)
    {
      char dir[1024];
      char *env = getenv(FLAVOR_UPPER);

      if (!hfile && instrument_source[0] != '\0' && strlen(instrument_source)) /* search in instrument source location */
      {
        char *path_pos   = NULL;
        /* extract path: searches for last file separator */
        path_pos    = strrchr(instrument_source, MC_PATHSEP_C);  /* last PATHSEP */
        if (path_pos) {
          long path_length = path_pos +1 - instrument_source;  /* from start to path+sep */
          if (path_length) {
            strncpy(dir, instrument_source, path_length);
            dir[path_length] = '\0';
            snprintf(path, 1024, "%s%c%s", dir, MC_PATHSEP_C, File);
            hfile = fopen(path, Mode);
          }
        }
      }
      if (!hfile && instrument_exe[0] != '\0' && strlen(instrument_exe)) /* search in PWD instrument executable location */
      {
        char *path_pos   = NULL;
        /* extract path: searches for last file separator */
        path_pos    = strrchr(instrument_exe, MC_PATHSEP_C);  /* last PATHSEP */
        if (path_pos) {
          long path_length = path_pos +1 - instrument_exe;  /* from start to path+sep */
          if (path_length) {
            strncpy(dir, instrument_exe, path_length);
            dir[path_length] = '\0';
            snprintf(path, 1024, "%s%c%s", dir, MC_PATHSEP_C, File);
            hfile = fopen(path, Mode);
          }
        }
      }
      if (!hfile) /* search in MCSTAS/data */
      {
        snprintf(path, 1024, "%s%c%s%c%s", env ? env : MCSTAS, MC_PATHSEP_C, "data", MC_PATHSEP_C, File);
        hfile = fopen(path, Mode);
      }
      if (!hfile) /* search in MVCSTAS/contrib */
      {
        snprintf(path, 1024, "%s%c%s%c%s", env ? env : MCSTAS, MC_PATHSEP_C, "contrib", MC_PATHSEP_C, File);
        hfile = fopen(path, Mode);
      }
      if(!hfile)
      {
        // fprintf(stderr, "Warning: Could not open input file '%s' (Open_File)\n", File);
        return (NULL);
      }
    }
    if (Path) strncpy(Path, path, 1024);
    return(hfile);
  } /* end Open_File */

/*******************************************************************************
* long Read_Table(t_Table *Table, char *name, int block_number)
*   ACTION: read a single Table from a text file
*   input   Table: pointer to a t_Table structure
*           name:  file name from which table should be extracted
*           block_number: if the file does contain more than one
*                 data block, then indicates which one to get (from index 1)
*                 a 0 value means append/catenate all
*   return  initialized single Table t_Table structure containing data, header, ...
*           number of read elements (-1: error, 0:header only)
* The routine stores any line starting with '#', '%' and ';' into the header
* File is opened, read and closed
* Other lines are interpreted as numerical data, and stored.
* Data block should be a rectangular matrix or vector.
* Data block may be rebinned with Table_Rebin (also sort in ascending order)
*******************************************************************************/
  long Table_Read(t_Table *Table, char *File, long block_number)
  { /* reads all or a single data block from 'file' and returns a Table structure  */
    return(Table_Read_Offset(Table, File, block_number, NULL, 0));
  } /* end Table_Read */

/*******************************************************************************
* long Table_Read_Offset(t_Table *Table, char *name, int block_number, long *offset
*                        long max_rows)
*   ACTION: read a single Table from a text file, starting at offset
*     Same as Table_Read(..) except:
*   input   offset:    pointer to an offset (*offset should be 0 at start)
*           max_rows: max number of data rows to read from file (0 means all)
*   return  initialized single Table t_Table structure containing data, header, ...
*           number of read elements (-1: error, 0:header only)
*           updated *offset position (where end of reading occured)
*******************************************************************************/
  long Table_Read_Offset(t_Table *Table, char *File,
                         long block_number, long *offset,
                         long max_rows)
  { /* reads all/a data block in 'file' and returns a Table structure  */
    FILE *hfile;
    long  nelements=0;
    long  begin=0;
    long  filesize=0;
    char  name[1024];
    char  path[1024];
    struct stat stfile;

    /*Need to be able to store the pointer*/
    if (!Table) return(-1);

    /*TK: Valgrind flags it as usage of uninitialised variable: */
    Table->quiet = 0;
    Table_Init(Table, 0, 0);

    //if (offset && *offset) snprintf(name, 1024, "%s@%li", File, *offset);
    //else                   
    strncpy(name, File, 1024);
    if(offset && *offset){
        begin=*offset;
    }
    /* Check if the table has already been read from file.
     * If so just reuse the table, if not (this is flagged by returning NULL
     * set up a new table and read the data into it */
    t_Table *tab_p= Table_File_List_find(name,block_number,begin);
    if ( tab_p!=NULL ){
        /*table was found in the Table_File_List*/
        *Table=*tab_p;
        MPI_MASTER(
            if(Table->quiet<1)
              printf("Reusing input file '%s' (Table_Read_Offset)\n", name);
            );
        return Table->rows*Table->columns;
    }

    /* open the file */
    hfile = Open_File(File, "r", path);
    if (!hfile) return(-1);
    else {
      MPI_MASTER(
          if(Table->quiet<1)
            printf("Opening input file '%s' (Table_Read_Offset)\n", path);
          );
    }
    
    /* read file state */
    stat(path,&stfile); filesize = stfile.st_size;
    if (offset && *offset) fseek(hfile, *offset, SEEK_SET);
    begin     = ftell(hfile);

    /* read file content and set the Table */
    nelements = Table_Read_Handle(Table, hfile, block_number, max_rows, name);
    Table->begin = begin;
    Table->end   = ferror(hfile) ? begin : ftell(hfile);
    Table->filesize = (filesize>0 ? filesize : 0);
    Table_Stat(Table);
    
    Table_File_List_store(Table);

    if (offset) *offset=Table->end;
    fclose(hfile);
    return(nelements);

  } /* end Table_Read_Offset */

/*******************************************************************************
* long Table_Read_Offset_Binary(t_Table *Table, char *File, char *type,
*                               long *offset, long rows, long columns)
*   ACTION: read a single Table from a binary file, starting at offset
*     Same as Table_Read_Offset(..) except that it handles binary files.
*   input   type: may be "float"/NULL or "double"
*           offset: pointer to an offset (*offset should be 0 at start)
*           rows   : number of rows (0 means read all)
*           columns: number of columns
*   return  initialized single Table t_Table structure containing data, header, ...
*           number of read elements (-1: error, 0:header only)
*           updated *offset position (where end of reading occured)
*******************************************************************************/
  long Table_Read_Offset_Binary(t_Table *Table, char *File, char *type,
                                long *offset, long rows, long columns)
  { /* reads all/a data block in binary 'file' and returns a Table structure  */
    long    nelements, sizeofelement;
    long    filesize;
    FILE   *hfile;
    char    path[1024];
    struct stat stfile;
    double *data    = NULL;
    double *datatmp = NULL;
    long    i;
    long    begin;

    if (!Table) return(-1);

    Table_Init(Table, 0, 0);
    
    /* open the file */
    hfile = Open_File(File, "r", path);
    if (!hfile) return(-1);
    else {
      MPI_MASTER(
          if(Table->quiet<1)
            printf("Opening input file '%s' (Table_Read, Binary)\n", path);
      );
    }
    
    /* read file state */
    stat(File,&stfile);
    filesize = stfile.st_size;
    Table->filesize=filesize;
    
    /* read file content */
    if (type && !strcmp(type,"double")) sizeofelement = sizeof(double);
    else  sizeofelement = sizeof(float);
    if (offset && *offset) fseek(hfile, *offset, SEEK_SET);
    begin     = ftell(hfile);
    if (rows && filesize > sizeofelement*columns*rows)
      nelements = columns*rows;
    else nelements = (long)(filesize/sizeofelement);
    if (!nelements || (offset && filesize <= *offset)) {
      fclose(hfile);
      return(0);
    }
    data    = (double*)malloc(nelements*sizeofelement);
    if (!data) {
      if(!(Table->quiet>1))
        fprintf(stderr,"Error: allocating %ld elements for %s file '%s'. Too big (Table_Read_Offset_Binary).\n", nelements, type, File);
      exit(-1);
    }
    nelements = fread(data, sizeofelement, nelements, hfile);

    if (!nelements)
    {
      if(!(Table->quiet>1))
        fprintf(stderr,"Error: reading %ld elements from %s file '%s' (Table_Read_Offset_Binary)\n", nelements, type, File);
      exit(-1);
    }
    Table->begin   = begin;
    Table->end     = ftell(hfile);
    if (offset) *offset=Table->end;
    fclose(hfile);

    datatmp = (double*)realloc(data, (double)nelements*sizeofelement);
    if (!datatmp) {
      free(data);
      fprintf(stderr,"Error: reallocating %ld elements for %s file '%s'. Too big (Table_Read_Offset_Binary).\n", nelements, type, File);
      exit(-1);
    } else {
      data = datatmp;
    }
    /* copy file data into Table */
    if (type && !strcmp(type,"double")) Table->data = data;
    else {
      float  *s;
      double *dataf;
      s     = (float*)data;
      dataf = (double*)malloc(sizeof(double)*nelements);
      if (!dataf) {
	fprintf(stderr, "Could not allocate data block of size %ld\n", nelements);
	exit(-1);
      }
      for (i=0; i<nelements; i++)
        dataf[i]=s[i];
      free(data);
      Table->data = dataf;
    }
    strncpy(Table->filename, File, 1024);
    Table->rows    = nelements/columns;
    Table->columns = columns;
    Table->array_length = 1;
    Table->block_number = 1;

    Table_Stat(Table);

    return(nelements);
  } /* end Table_Read_Offset_Binary */

/*******************************************************************************
* long Table_Read_Handle(t_Table *Table, FILE *fid, int block_number, long max_rows, char *name)
*   ACTION: read a single Table from a text file handle (private)
*   input   Table:pointer to a t_Table structure
*           fid:  pointer to FILE handle
*           block_number: if the file does contain more than one
*                 data block, then indicates which one to get (from index 1)
*                 a 0 value means append/catenate all
*           max_rows: if non 0, only reads that number of lines
*   return  initialized single Table t_Table structure containing data, header, ...
*           modified Table t_Table structure containing data, header, ...
*           number of read elements (-1: error, 0:header only)
* The routine stores any line starting with '#', '%' and ';' into the header
* Other lines are interpreted as numerical data, and stored.
* Data block should be a rectangular matrix or vector.
* Data block may be rebined with Table_Rebin (also sort in ascending order)
*******************************************************************************/
  long Table_Read_Handle(t_Table *Table, FILE *hfile,
                         long block_number, long max_rows, char *name)
  { /* reads all/a data block from 'file' handle and returns a Table structure  */
    double *Data              = NULL;
    double *Datatmp           = NULL;
    char *Header              = NULL;
    char *Headertmp           = NULL;
    long  malloc_size         = CHAR_BUF_LENGTH;
    long  malloc_size_h       = 4096;
    long  Rows = 0,   Columns = 0;
    long  count_in_array      = 0;
    long  count_in_header     = 0;
    long  count_invalid       = 0;
    long  block_Current_index = 0;
    char  flag_End_row_loop   = 0;

    if (!Table) return(-1);
    Table_Init(Table, 0, 0);
    if (name && name[0]!='\0') strncpy(Table->filename, name, 1024);

    if(!hfile) {
       fprintf(stderr, "Error: File handle is NULL (Table_Read_Handle).\n");
       return (-1);
    }
    Header = (char*)  calloc(malloc_size_h, sizeof(char));
    Data   = (double*)calloc(malloc_size,   sizeof(double));
    if ((Header == NULL) || (Data == NULL)) {
       fprintf(stderr, "Error: Could not allocate Table and Header (Table_Read_Handle).\n");
       free(Header); free(Data);
       return (-1);
    }

    int flag_In_array = 0;
    char  *line=malloc(1024*CHAR_BUF_LENGTH*sizeof(char));
    if (!line) {
      fprintf(stderr,"Could not allocate line buffer\n");
      exit(-1);
    }
    do { /* while (!flag_End_row_loop) */
      long  back_pos=0;   /* ftell start of line */

      back_pos = ftell(hfile);
      if (fgets(line, 1024*CHAR_BUF_LENGTH, hfile) != NULL) { /* analyse line */
        /* first skip blank and tabulation characters */
        int i = strspn(line, " \t");

        /* handle comments: stored in header */
        if (NULL != strchr("#%;/", line[i]))
        { /* line is a comment */
          count_in_header += strlen(line);
          if (count_in_header >= malloc_size_h) {
            /* if succeed and in array : add (and realloc if necessary) */
            malloc_size_h = count_in_header+4096;
            char *Headertmp = (char*)realloc(Header, malloc_size_h*sizeof(char));
	    if(!Headertmp) {
	      fprintf(stderr, "Error: Could not reallocate Header (Table_Read_Handle).\n");
		     free(Header);
		     free(Data);
		     free(line);
		     return (-1);
	    } else {
	      Header = Headertmp;
	    }
          }
          strncat(Header, line, 4096);
          flag_In_array=0;
          /* exit line and file if passed desired block */
          if (block_number > 0 && block_number == block_Current_index) {
            flag_End_row_loop = 1;
          }

          /* Continue with next line */
          continue;
        }
        if (strstr(line, "***"))
        {
          count_invalid++;
          /* Continue with next line */
          continue;
        }

        /* get the number of columns splitting line with strtok */
        char  *lexeme;
        char  flag_End_Line = 0;
        long  block_Num_Columns = 0;
        const char seps[] = " ,;\t\n\r";

        lexeme = strtok(line, seps);
        while (!flag_End_Line) {
          if ((lexeme != NULL) && (lexeme[0] != '\0')) {
            /* reading line: the token is not empty */
            double X;
            int    count=1;
            /* test if we have 'NaN','Inf' */
            if (!strncasecmp(lexeme,"NaN",3))
              X = 0;
            else if (!strncasecmp(lexeme,"Inf",3) || !strncasecmp(lexeme,"+Inf",4))
              X = FLT_MAX;
            else if (!strncasecmp(lexeme,"-Inf",4))
              X = -FLT_MAX;
            else
              count = sscanf(lexeme,"%lg",&X);
            if (count == 1) {
              /* reading line: the token is a number in the line */
              if (!flag_In_array) {
                /* reading num: not already in a block: starts a new data block */
                block_Current_index++;
                flag_In_array    = 1;
                block_Num_Columns= 0;
                if (block_number > 0) {
                  /* initialise a new data block */
                  Rows = 0;
                  count_in_array = 0;
                } /* else append */
              }
              /* reading num: all blocks or selected block */
              if (flag_In_array && (block_number == 0 ||
                  block_number == block_Current_index)) {
                /* starting block: already the desired number of rows ? */
                if (block_Num_Columns == 0 &&
                    max_rows > 0 && Rows >= max_rows) {
                  flag_End_Line      = 1;
                  flag_End_row_loop  = 1;
                  flag_In_array      = 0;
                  /* reposition to begining of line (ignore line) */
                  fseek(hfile, back_pos, SEEK_SET);
                } else { /* store into data array */
                  if (count_in_array >= malloc_size) {
                    /* realloc data buffer if necessary */
                    malloc_size = count_in_array*1.5;
                    Datatmp = (double*) realloc(Data, malloc_size*sizeof(double));
                    if (Datatmp == NULL) {
                      fprintf(stderr, "Error: Can not re-allocate memory %zi (Table_Read_Handle).\n",
                              malloc_size*sizeof(double));
		      free(Data);
		      free(Header);
		      free(line);
                      return (-1);
                    } else {
                      Data=Datatmp;
                    }
                  }
                  if (0 == block_Num_Columns) Rows++;
                  Data[count_in_array] = X;
                  count_in_array++;
                  block_Num_Columns++;
                }
              } /* reading num: end if flag_In_array */
            } /* end reading num: end if sscanf lexeme -> numerical */
            else {
              /* reading line: the token is not numerical in that line. end block */
              if (block_Current_index == block_number) {
                flag_End_Line = 1;
                flag_End_row_loop = 1;
              } else {
                flag_In_array = 0;
                flag_End_Line = 1;
              }
            }
          }
          else {
            /* no more tokens in line */
            flag_End_Line = 1;
            if (block_Num_Columns > 0) Columns = block_Num_Columns;
          }

          // parse next token
          lexeme = strtok(NULL, seps);

        } /* while (!flag_End_Line) */
      } /* end: if fgets */
      else flag_End_row_loop = 1; /* else fgets : end of file */
    } while (!flag_End_row_loop); /* end while flag_End_row_loop */
    free(line);

    Table->block_number = block_number;
    Table->array_length = 1;

    // shrink header to actual size (plus terminating 0-byte)
    if (count_in_header) {
      Headertmp = (char*)realloc(Header, count_in_header*sizeof(char) + 1);
      if(!Headertmp) {
	fprintf(stderr, "Error: Could not shrink Header (Table_Read_Handle).\n");
	free(Header);
	free(Data);
	return (-1);
      } else {
        Header = Headertmp;
      }
    }
    Table->header = Header;

    if (count_in_array*Rows*Columns == 0)
    {
      Table->rows         = 0;
      Table->columns      = 0;
      free(Data);
      return (0);
    }
    if (Rows * Columns != count_in_array)
    {
      fprintf(stderr, "Warning: Read_Table :%s %s Data has %li values that should be %li x %li\n",
        (Table->filename[0] != '\0' ? Table->filename : ""),
        (!block_number ? " catenated" : ""),
        count_in_array, Rows, Columns);
      Columns = count_in_array; Rows = 1;
    }
    if (count_invalid)
    {
      fprintf(stderr,"Warning: Read_Table :%s %s Data has %li invalid lines (*****). Ignored.\n",
      (Table->filename[0] != '\0' ? Table->filename : ""),
        (!block_number ? " catenated" : ""),
        count_invalid);
    }
    Datatmp     = (double*)realloc(Data, count_in_array*sizeof(double));
    if(!Datatmp) {
      fprintf(stderr, "Error: Could reallocate Data block to %li doubles (Table_Read_Handle).\n", count_in_array);
      free(Data);
      return (-1);
    } else {
      Data = Datatmp;
    }
    Table->data         = Data;
    Table->rows         = Rows;
    Table->columns      = Columns;

    return (count_in_array);

  } /* end Table_Read_Handle */

/*******************************************************************************
* long Table_Rebin(t_Table *Table)
*   ACTION: rebin a single Table, sorting 1st column in ascending order
*   input   Table: single table containing data.
*                  The data block is reallocated in this process
*   return  updated Table with increasing, evenly spaced first column (index 0)
*           number of data elements (-1: error, 0:empty data)
*******************************************************************************/
  long Table_Rebin(t_Table *Table)
  {
    double new_step=0;
    long   i;
    /* performs linear interpolation on X axis (0-th column) */

    if (!Table) return(-1);
    if (!Table->data 
    || Table->rows*Table->columns == 0 || !Table->step_x)
      return(0);
    Table_Stat(Table); /* recompute statitstics and minimal step */
    new_step = fabs(Table->step_x); /* minimal step in 1st column, negative on a decreasing table */

    if (!(Table->constantstep)) /* not already evenly spaced */
    {
      long Length_Table;
      double *New_Table;

      Length_Table = ceil(fabs(Table->max_x - Table->min_x)/new_step)+1;
      /*return early if the rebinned table will become too large*/
      if (Length_Table > mcread_table_rebin_maxsize){
        fprintf(stderr,"WARNING: (Table_Rebin): Rebinning table from %s would exceed 1M rows. Skipping.\n", Table->filename); 
        return(Table->rows*Table->columns);
      }
      New_Table    = (double*)malloc(Length_Table*Table->columns*sizeof(double));
      if (!New_Table) {
	fprintf(stderr,"Could not allocate New_Table of size %ld x %ld\n", Length_Table, Table->columns);
	exit(-1);
      }
      for (i=0; i < Length_Table; i++)
      {
        long   j;
        double X;
        X = Table->min_x + i*new_step;
        New_Table[i*Table->columns] = X;
        for (j=1; j < Table->columns; j++)
          New_Table[i*Table->columns+j]
                = Table_Value(*Table, X, j);
      } /* end for i */

      Table->rows = Length_Table;
      Table->step_x = new_step;
      Table->max_x = Table->min_x + (Length_Table-1)*new_step; 
      /*max might not be the same anymore
       * Use Length_Table -1 since the first and laset rows are the limits of the defined interval.*/
      {
        double *Old_Table = Table->data;
        Table->data = New_Table;
        Table->constantstep=1;
        /* keep the file cache consistent: it may hold (a copy of) this Table */
        if (Table_File_List_Handler(REBIN, Table, Old_Table) == NULL)
          free(Old_Table);
      }
    } /* end else (!constantstep) */
    return (Table->rows*Table->columns);
  } /* end Table_Rebin */

/*******************************************************************************
* double Table_Index(t_Table Table, long i, long j)
*   ACTION: read an element [i,j] of a single Table
*   input   Table: table containing data
*           i : index of row      (0:Rows-1)
*           j : index of column   (0:Columns-1)
*   return  Value = data[i][j]
* Returns Value from the i-th row, j-th column of Table
* Tests are performed on indexes i,j to avoid errors
*******************************************************************************/

#ifndef MIN
#define MIN(a, b)  (((a) < (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)  (((a) > (b)) ? (a) : (b))
#endif

// 1 for a monotonic table whose 1st column decreases (row 0 holds max_x)
#pragma acc routine
static int Table_Decreasing(t_Table *Table)
{
  long last_row = Table->rows - 1;
  if (!Table->monotonic || last_row < 1 || !Table->data) return 0;
  return Table->data[0] > Table->data[last_row*Table->columns];
}

double Table_Index(t_Table Table, long i, long j)
{
  long AbsIndex;

  if (Table.rows == 1 || Table.columns == 1) {
    /* vector */
    j = MIN(MAX(0, i+j), Table.columns*Table.rows - 1);
    i = 0;
  } else {
    /* matrix */
    i = MIN(MAX(0, i), Table.rows - 1);
    j = MIN(MAX(0, j), Table.columns - 1);
  }

  /* handle vectors specifically */
  AbsIndex = i*(Table.columns)+j;

  if (Table.data != NULL)
    return (Table.data[AbsIndex]);
  else
    return 0;
} /* end Table_Index */

/*******************************************************************************
* void Table_SetElement(t_Table *Table, long i, long j, double value)
*   ACTION: set an element [i,j] of a single Table
*   input   Table: table containing data
*           i : index of row      (0:Rows-1)
*           j : index of column   (0:Columns-1)
*           value = data[i][j]
* Returns 0 in case of error
* Tests are performed on indexes i,j to avoid errors
*******************************************************************************/
int Table_SetElement(t_Table *Table, long i, long j,
                     double value)
{
  long AbsIndex;

  if (Table->rows == 1 || Table->columns == 1) {
    /* vector */
    j = MIN(MAX(0, i+j), Table->columns*Table->rows - 1); i=0;
  } else {
    /* matrix */
    i = MIN(MAX(0, i), Table->rows - 1);
    j = MIN(MAX(0, j), Table->columns - 1);
  }

  AbsIndex = i*(Table->columns)+j;
  if (Table->data != NULL) {
    Table->data[AbsIndex] = value;
    return 1;
  }

  return 0;
} /* end Table_SetElement */

/*******************************************************************************
* double Table_Value(t_Table Table, double X, long j)
*   ACTION: read column [j] of a single Table at row which 1st column is X
*   input   Table: table containing data.
*           X : data value in the first column (index 0)
*           j : index of column from which is extracted the Value (0:Columns-1)
*   return  Value = data[index for X][j] with linear interpolation
* Returns Value from the j-th column of Table corresponding to the
* X value for the 1st column (index 0)
* Tests are performed (within Table_Index) on indexes i,j to avoid errors
* NOTE: data should rather be monotonic, and evenly sampled.
*******************************************************************************/
/*******************************************************************************
* long Table_Value_Index(t_Table Table, double X, double *X1, double *X2)
*   ACTION: find the rows bracketing X in the 1st column, as used by Table_Value
*   input   Table: table containing data.
*           X : data value in the first column (index 0), min_x <= X <= max_x
*   return  Index, with *X1 = data[Index-1][0] <= X < *X2 = data[Index][0],
*           or *X1 >= X > *X2 on a decreasing table
*******************************************************************************/
// 1 when X lies between X1 and X2, X1 included, in the search direction:
// X1 <= X < X2 when direction is 1, X1 >= X > X2 when it is -1
#pragma acc routine
static int Table_In_Bracket(double direction, double X, double X1, double X2)
{
  return direction*X1 <= direction*X && direction*X < direction*X2;
}

#pragma acc routine
static long Table_Value_Index(t_Table Table, double X, double *X1, double *X2)
{
  long   Index = -1;
  int    found = 0;
  // 1 on an increasing table, -1 on a decreasing one, which is searched as
  // an increasing one in -x
  double direction = Table_Decreasing(&Table) ? -1 : 1;
  double first_x = direction > 0 ? Table.min_x : Table.max_x; // x of row 0
  double last_x  = direction > 0 ? Table.max_x : Table.min_x; // x of the last row

  *X1 = 0;
  *X2 = 0;

  // Use constant-time lookup when possible
  // a 1-row table is a vector to Table_Index, so there is no row to bracket
  if(Table.constantstep && Table.monotonic && Table.rows > 1) {
    // Index is the upper row of the bracket; floor can land one row off
    // when X is (almost) a table value
    Index = (long)floor(
              (X - first_x) / (last_x - first_x) * (Table.rows-1)) + 1;
    if (direction*Table_Index(Table,Index,0) <= direction*X) Index++;
    else if (direction*X < direction*Table_Index(Table,Index-1,0)) Index--;
    *X1 = Table_Index(Table,Index-1,0);
    *X2 = Table_Index(Table,Index  ,0);
    if (Table_In_Bracket(direction, X, *X1, *X2)) found = 1;
  }
  // Use binary search on large, monotonic tables
  else if(Table.monotonic && Table.rows > 100) {
    // row indices, Index runs over 1..rows-1 so the last interval is reachable
    long left = 0;
    long right = Table.rows;

    while (!Table_In_Bracket(direction, X, *X1, *X2) && (right - left > 1)) {
      Index = (left + right) / 2;

      *X1 = Table_Index(Table, Index-1, 0);
      *X2 = Table_Index(Table, Index,   0);

      if (direction*X < direction * *X1) {
        right = Index;
      } else {
        left  = Index;
      }
    }
    if (Table_In_Bracket(direction, X, *X1, *X2)) found = 1;
  }

  // Fall back to linear search, if no-one else has set X1, X2 correctly
  if (!found) {
    found = 1;
    /* look for index surrounding X in the table -> Index */
    for (Index=1; Index <= Table.rows-1; Index++) {
        *X1 = Table_Index(Table, Index-1,0);
        *X2 = Table_Index(Table, Index  ,0);
        if (Table_In_Bracket(direction, X, *X1, *X2)) break;
      } /* end for Index */
  }

  return Index;
} /* end Table_Value_Index */

double Table_Value(t_Table Table, double X, long j)
{
  long   Index = -1;
  double X1=0, Y1=0, X2=0, Y2=0;
  double ret=0;
  // max_x is in the last row of an increasing table, in row 0 of a decreasing one
  long   row_of_max_x = Table.rows-1;
  long   row_of_min_x = 0;

  if (Table_Decreasing(&Table)) {
    row_of_max_x = 0;
    row_of_min_x = Table.rows-1;
  }

  // beyond either end, the value at that end
  if (X > Table.max_x) return Table_Index(Table, row_of_max_x, j);
  if (X < Table.min_x) return Table_Index(Table, row_of_min_x, j);

  Index = Table_Value_Index(Table, X, &X1, &X2);

  Y1 = Table_Index(Table,Index-1, j);
  Y2 = Table_Index(Table,Index  , j);

#ifdef OPENACC
#define strcmp(a,b) str_comp(a,b)
#endif

  if (!strcmp(Table.method,"linear")) {
    ret = Table_Interp1d(X, X1,Y1, X2,Y2);
  }
  else if (!strcmp(Table.method,"nearest")) {
    ret = Table_Interp1d_nearest(X, X1,Y1, X2,Y2);
  }

#ifdef OPENACC
#ifdef strcmp
#undef strcmp
#endif
#endif

  return ret;
} /* end Table_Value */

/*******************************************************************************
* double Table_Value2d(t_Table Table, double X, double Y)
*   ACTION: read element [X,Y] of a matrix Table
*   input   Table: table containing data.
*           X : row index, may be non integer
*           Y : column index, may be non integer
*   return  Value = data[index X][index Y] with bi-linear interpolation
* Returns Value for the indices [X,Y]
* Tests are performed (within Table_Index) on indexes i,j to avoid errors
* NOTE: data should rather be monotonic, and evenly sampled.
*******************************************************************************/
double Table_Value2d(t_Table Table, double X, double Y)
  {
    long   x1,x2,y1,y2;
    double z11,z12,z21,z22;
    double ret=0;

    // clamp here, not in Table_Index: on a vector table Table_Index reads
    // position i+j along the vector, so an out-of-range row picks a neighbour
    X = MIN(MAX(0, X), Table.rows-1);
    Y = MIN(MAX(0, Y), Table.columns-1);
    x1 = (long)floor(X);
    y1 = (long)floor(Y);
    x2 = MIN(x1 + 1, Table.rows-1);
    y2 = MIN(y1 + 1, Table.columns-1);

    z11 = Table_Index(Table, x1, y1);

    if (y2 != y1) z12=Table_Index(Table, x1, y2); else z12 = z11;
    if (x2 != x1) z21=Table_Index(Table, x2, y1); else z21 = z11;
    if (y2 != y1) z22=Table_Index(Table, x2, y2); else z22 = z21;

#ifdef OPENACC
#define strcmp(a,b) str_comp(a,b)
#endif

    if (!strcmp(Table.method,"linear"))
      ret = Table_Interp2d(X,Y, x1,y1,x2,y2, z11,z12,z21,z22);
#ifdef OPENACC
#ifdef strcmp
#undef strcmp
#endif
#endif
    else {
      if (fabs(X-x1) < fabs(X-x2)) {
        if (fabs(Y-y1) < fabs(Y-y2)) ret = z11; else ret = z12;
      } else {
        if (fabs(Y-y1) < fabs(Y-y2)) ret = z21; else ret = z22;
      }
    }
    return ret;
  } /* end Table_Value2d */


/*******************************************************************************
* void Table_Free(t_Table *Table)
*   ACTION: free a single Table. First Call Table_File_list_gc. If this returns
*   non-zero it means there are more refernces to the table, and so the table
*   should not bee freed.
*   return: empty Table
*******************************************************************************/
  void Table_Free(t_Table *Table)
  {
    if( !Table_File_List_gc(Table) ){
       return;
    } 
    if (!Table) return;
    if (Table->data   != NULL) free(Table->data);
    if (Table->header != NULL) free(Table->header);
    Table->data   = NULL;
    Table->header = NULL;
  } /* end Table_Free */

/******************************************************************************
* void Table_Info(t_Table Table)
*    ACTION: print informations about a single Table
*******************************************************************************/
  long Table_Info(t_Table Table)
  {
    char buffer[256];
    long ret=0;

    if (!Table.block_number) strcpy(buffer, "catenated");
    else sprintf(buffer, "block %li", Table.block_number);
    printf("Table from file '%s' (%s)",
        Table.filename[0] != '\0' ? Table.filename : "", buffer);
    if ((Table.data != NULL) && (Table.rows*Table.columns))
    {
      printf(" is %li x %li ", Table.rows, Table.columns);
      if (Table.rows*Table.columns > 1)
        printf("(x=%g:%g)", Table.min_x, Table.max_x);
      else printf("(x=%g) ", Table.min_x);
      ret = Table.rows*Table.columns;
      if (Table.monotonic)    printf(", monotonic");
      if (Table.constantstep) printf(", constant step");
      printf(". interpolation: %s\n", Table.method);
    }
    else printf(" is empty.\n");

    if (Table.header && strlen(Table.header)) {
      char *header;
      int  i;
      header = malloc(80);
      if (!header) return(ret);
      for (i=0; i<80; header[i++]=0);
      strncpy(header, Table.header, 75);
      if (strlen(Table.header) > 75) {
        strcat( header, " ...");
      }
      for (i=0; i<strlen(header); i++)
        if (header[i] == '\n' || header[i] == '\r') header[i] = ';';
      printf("  '%s'\n", header);
      free(header);
    }

    return(ret);
  } /* end Table_Info */

/******************************************************************************
* long Table_Init(t_Table *Table, m, n)
*   ACTION: initialise a Table to empty m by n table
*   return: empty Table
******************************************************************************/
long Table_Init(t_Table *Table, long rows, long columns)
{
  double *data=NULL;
  long   i;

  if (!Table) return(0);

  Table->header  = NULL;
  Table->filename[0]= '\0';
  Table->filesize= 0;
  Table->min_x   = 0;
  Table->max_x   = 0;
  Table->step_x  = 0;
  Table->block_number = 0;
  Table->array_length = 0;
  Table->monotonic    = 0;
  Table->constantstep = 0;
  Table->begin   = 0;
  Table->end     = 0;
  strcpy(Table->method,"linear");

  if (rows*columns >= 1) {
    data    = (double*)malloc(rows*columns*sizeof(double));
    if (data) for (i=0; i < rows*columns; data[i++]=0);
    else {
      if(Table->quiet<2)
        fprintf(stderr,"Error: allocating %ld double elements."
            "Too big (Table_Init).\n", rows*columns);
      rows = columns = 0;
    }
  }
  Table->rows    = (rows >= 1 ? rows : 0);
  Table->columns = (columns >= 1 ? columns : 0);
  Table->data    = data;
  return(Table->rows*Table->columns);
} /* end Table_Init */

/******************************************************************************
* long Table_Write(t_Table Table, char *file, x1,x2, y1,y2)
*   ACTION: write a Table to disk (ascii).
*     when x1=x2=0 or y1=y2=0, the table default limits are used.
*   return: 0=all is fine, non-0: error
*******************************************************************************/
MCDETECTOR Table_Write(t_Table Table, char *file, char *xl, char *yl, 
  double x1, double x2, double y1, double y2)
{
  MCDETECTOR detector;

  if ((Table.data == NULL) && (Table.rows*Table.columns)) {
    detector.m = 0;
    detector.xmin = 0;
    detector.xmax = 0;
    detector.ymin = 0;
    detector.ymax = 0;
    detector.zmin = 0;
    detector.zmax = 0; 
    detector.intensity = 0;
    detector.error = 0;
    detector.events = 0;
    detector.min = 0;
    detector.max = 0;
    detector.mean = 0;
    detector.centerX = 0;
    detector.halfwidthX = 0;
    detector.centerY = 0;
    detector.halfwidthY = 0;
    detector.rank = 0;
    detector.istransposed = 0;
    detector.n = 0;
    detector.p = 0;
    detector.date_l = 0;
    detector.p0 = NULL;
    detector.p1 = NULL;
    detector.p2 = NULL;
    return(detector); /* Table is empty - nothing to do */
  }
  if (!x1 && !x2) {
    x1 = Table.min_x;
    x2 = Table.max_x;
  }
  if (!y1 && !y2) {
    y1 = 1;
    y2 = Table.columns;
  }

  /* transfer content of the Table into a 2D detector */
  Coords coords = { 0, 0, 0};
  Rotation rot;
  rot_set_rotation(rot, 0, 0, 0);
  
  if (Table.rows == 1 || Table.columns == 1) {
    detector = mcdetector_out_1D(Table.filename,
                      xl ? xl : "", yl ? yl : "",
                      "x", x1, x2,
                      Table.rows * Table.columns,
                      NULL, Table.data, NULL,
		      file, file, coords, rot,9999);
  } else {
    detector = mcdetector_out_2D(Table.filename,
                      xl ? xl : "", yl ? yl : "",
                      x1, x2, y1, y2,
                      Table.rows, Table.columns,
                      NULL, Table.data, NULL,
		      file, file, coords, rot,9999);
  }
  return(detector);
}

/******************************************************************************
* void Table_Stat(t_Table *Table)
*   ACTION: computes min/max/mean step of 1st column for a single table (private)
*   return: updated Table
*******************************************************************************/
  static void Table_Stat(t_Table *Table)
  {
    long   i;
    double max_x, min_x;
    double row=1;
    char   monotonic=1;
    char   constantstep=1;
    double step=0;
    long n;

    if (!Table) return;
    if (!Table->rows || !Table->columns) return;
    if (Table->rows == 1) row=0; // single row
    max_x = -FLT_MAX;
    min_x =  FLT_MAX;
    n     = (row ? Table->rows : Table->columns);
    /* get min and max of first column/vector */
    for (i=0; i < n; i++)
    {
      double X;
      X = (row ? Table_Index(*Table,i  ,0)
                               : Table_Index(*Table,0, i));
      if (X < min_x) min_x = X;
      if (X > max_x) max_x = X;
    } /* for */
    
    /* test for monotonicity and constant step if the table is an XY or single vector */
    if (n > 1) {
      double dir = 0; /* sign of the first non-zero step */
      /* mean step */
      step = (max_x - min_x)/(n-1);
      /* now test if table is monotonic on first column, and get minimal step size */
      for (i=0; i < n-1; i++) {
        double X, diff;;
        X    = (row ? Table_Index(*Table,i  ,0)
                    : Table_Index(*Table,0,  i));
        diff = (row ? Table_Index(*Table,i+1,0)
                    : Table_Index(*Table,0,  i+1)) - X;
        if (diff && fabs(diff) < fabs(step)) step = diff;
        /* change sign ? monotonic increasing or decreasing */
        if (diff && !dir) dir = diff;
        if (dir*diff < 0 && monotonic)
          monotonic = 0;
      } /* end for */
      
      /* now test if steps are constant within READ_TABLE_STEPTOL */
      if(!step){
        /*means there's a disconitnuity -> not constantstep*/
        constantstep=0;
      }else if (monotonic) {
        for (i=0; i < n-1; i++) {
          double X, diff;
          X    = (row ? Table_Index(*Table,i  ,0)
              : Table_Index(*Table,0,  i));
          diff = (row ? Table_Index(*Table,i+1,0)
              : Table_Index(*Table,0,  i+1)) - X;
          if ( fabs(step)*(1+READ_TABLE_STEPTOL) < fabs(diff) ||
                fabs(diff) < fabs(step)*(1-READ_TABLE_STEPTOL) )
          { constantstep = 0; break; }
        }
      }

    }
    Table->step_x= step;
    Table->max_x = max_x;
    Table->min_x = min_x;
    Table->monotonic = monotonic;
    Table->constantstep = constantstep;
  } /* end Table_Stat */

/******************************************************************************
* t_Table *Table_Read_Array(char *File, long *blocks)
*   ACTION: read as many data blocks as available, iteratively from file
*   return: initialized t_Table array, last element is an empty Table.
*           the number of extracted blocks in non NULL pointer *blocks
*******************************************************************************/
  t_Table *Table_Read_Array(char *File, long *blocks)
  {
    t_Table *Table_Array    = NULL;
    t_Table *Table_Arraytmp = NULL;
    long offset=0;
    long block_number=0;
    long allocated=256;
    long nelements=1;

    /* first allocate an initial empty t_Table array */
    Table_Array = (t_Table *)malloc(allocated*sizeof(t_Table));
    if (!Table_Array) {
      fprintf(stderr, "Error: Can not allocate memory %zi (Table_Read_Array).\n",
         allocated*sizeof(t_Table));
      *blocks = 0;
      return (NULL);
    }

    while (nelements > 0)
    {
      t_Table Table;

      /* if ok, set t_Table block number else exit loop */
      block_number++;
      Table.block_number = block_number;
      
      /* access file at offset and get following block. Block number is from the set offset
       * hence the hardcoded 1 - i.e. the next block counted from offset.*/
      nelements = Table_Read_Offset(&Table, File, 1, &offset,0);
      /*if the block is empty - don't store it*/
      if (nelements>0){
          /* if t_Table array is not long enough, expand and realocate */
          if (block_number >= allocated-1) {
              allocated += 256;
              Table_Arraytmp = (t_Table *)realloc(Table_Array,
                      allocated*sizeof(t_Table));
              if (!Table_Arraytmp) {
                  fprintf(stderr, "Error: Can not re-allocate memory %zi (Table_Read_Array).\n",
                          allocated*sizeof(t_Table));
                  free(Table_Array);
                  *blocks = 0;
                  return (NULL);
              } else {
                Table_Array = Table_Arraytmp;
              }
          }
          /* store it into t_Table array */
          //snprintf(Table.filename, 1024, "%s#%li", File, block_number-1);
          Table_Array[block_number-1] = Table;
      }
      /* continues until we find an empty block */
    }
    /* send back number of extracted blocks */
    if (blocks) *blocks = block_number-1;

    /* now store total number of elements in Table array */
    for (offset=0; offset < block_number;
      Table_Array[offset++].array_length = block_number-1);

    return(Table_Array);
  } /* end Table_Read_Array */
/*******************************************************************************
* void Table_Free_Array(t_Table *Table)
*   ACTION: free a Table array
*******************************************************************************/
  void Table_Free_Array(t_Table *Table)
  {
    long index;
    if (!Table) return;
    for (index=0;index < Table[0].array_length; index++){
            Table_Free(&Table[index]);
    }
    free(Table);
  } /* end Table_Free_Array */

/******************************************************************************
* long Table_Info_Array(t_Table *Table)
*    ACTION: print informations about a Table array
*    return: number of elements in the Table array
*******************************************************************************/
  long Table_Info_Array(t_Table *Table)
  {
    long index=0;

    if (!Table) return(-1);
    while (index < Table[index].array_length
       && (Table[index].data || Table[index].header)
       && (Table[index].rows*Table[index].columns) ) {
      Table_Info(Table[index]);
      index++;
    }
    printf("This Table array contains %li elements\n", index);
    return(index);
  } /* end Table_Info_Array */

/******************************************************************************
* char **Table_ParseHeader(char *header, symbol1, symbol2, ..., NULL)
*    ACTION: search for char* symbols in header and return their value or NULL
*            the search is not case sensitive.
*            Last argument MUST be NULL
*    return: array of char* with line following each symbol, or NULL if not found
*******************************************************************************/
#ifndef MyNL_ARGMAX
#define MyNL_ARGMAX 50
#endif

static int Table_ParseHeader_wordchar(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

/* Find symbol in header as a whole word (like regex \b...\b), not case
   sensitive. Word boundaries are only required where the symbol itself starts
   or ends with a word character, so "sigma_a " or "e_min=" match as given.
   E.g. "Vc" must not match inside a file name such as /tmp/tmp.0.aVcX9q,
   which cif2hkl writes into the header before the real "Vc" line. */
static char *Table_ParseHeader_find(char *header, char *symbol) {
  size_t len = strlen(symbol);
  char *pos = header;
  while ((pos = (char*)strcasestr(pos, symbol))) {
    int start_ok = !Table_ParseHeader_wordchar(symbol[0])
                || pos == header || !Table_ParseHeader_wordchar(pos[-1]);
    int end_ok   = !Table_ParseHeader_wordchar(symbol[len-1])
                || !Table_ParseHeader_wordchar(pos[len]);
    if (start_ok && end_ok) return pos;
    pos++;
  }
  return NULL;
}

char **Table_ParseHeader_backend(char *header, ...){
  va_list ap;
  char exit_flag=0;
  int counter   =0;
  char **ret    =NULL;
  if (!header || header[0]=='\0') return(NULL);

  ret = (char**)calloc(MyNL_ARGMAX, sizeof(char*));
  if (!ret) {
    printf("Table_ParseHeader: Cannot allocate %i values array for Parser (Table_ParseHeader).\n",
      MyNL_ARGMAX);
    return(NULL);
  }
  for (counter=0; counter < MyNL_ARGMAX; ret[counter++] = NULL);
  counter=0;

  va_start(ap, header);
  while(!exit_flag && counter < MyNL_ARGMAX-1)
  {
    char *arg_char=NULL;
    char *pos     =NULL;
    /* get variable argument value as a char */
    arg_char = va_arg(ap, char *);
    if (!arg_char || arg_char[0]=='\0'){
      exit_flag = 1; break;
    }
    /* search for the symbol in the header */
    pos = Table_ParseHeader_find(header, arg_char);
    if (pos) {
      char *eol_pos;
      eol_pos = strchr(pos+strlen(arg_char), '\n');
      if (!eol_pos)
        eol_pos = strchr(pos+strlen(arg_char), '\r');
      if (!eol_pos)
        eol_pos = pos+strlen(pos)-1;
      ret[counter] = (char*)malloc(eol_pos - pos);
      if (!ret[counter]) {
        printf("Table_ParseHeader: Cannot allocate value[%i] array for Parser searching for %s (Table_ParseHeader).\n",
          counter, arg_char);
        exit_flag = 1; break;
      }
      strncpy(ret[counter], pos+strlen(arg_char), eol_pos - pos - strlen(arg_char));
      ret[counter][eol_pos - pos - strlen(arg_char)]='\0';
    }
    counter++;
  }
  va_end(ap);
  return(ret);
} /* Table_ParseHeader */

/******************************************************************************
* double Table_Interp1d(x, x1, y1, x2, y2)
*    ACTION: interpolates linearly at x between y1=f(x1) and y2=f(x2)
*    return: y=f(x) value
*******************************************************************************/
double Table_Interp1d(double x,
  double x1, double y1,
  double x2, double y2)
{
  double slope;
  if (x2 == x1) return (y1+y2)/2;
  if (y1 == y2) return  y1;
  slope = (y2 - y1)/(x2 - x1);
  return y1+slope*(x - x1);
} /* Table_Interp1d */

/******************************************************************************
* double Table_Interp1d_nearest(x, x1, y1, x2, y2)
*    ACTION: table lookup with nearest method at x between y1=f(x1) and y2=f(x2)
*    return: y=f(x) value
*******************************************************************************/
double Table_Interp1d_nearest(double x,
  double x1, double y1,
  double x2, double y2)
{
  if (fabs(x-x1) < fabs(x-x2)) return (y1);
  else return(y2);
} /* Table_Interp1d_nearest */

/******************************************************************************
* double Table_Interp2d(x,y, x1,y1, x2,y2, z11,z12,z21,z22)
*    ACTION: interpolates bi-linearly at (x,y) between z1=f(x1,y1) and z2=f(x2,y2)
*    return: z=f(x,y) value
*    x,y |   x1   x2
*    ----------------
*     y1 |   z11  z21
*     y2 |   z12  z22
*******************************************************************************/
double Table_Interp2d(double x, double y,
  double x1, double y1,
  double x2, double y2,
  double z11, double z12, double z21, double z22)
{
  double ratio_x, ratio_y;
  if (x2 == x1) return Table_Interp1d(y, y1,z11, y2,z12);
  if (y1 == y2) return Table_Interp1d(x, x1,z11, x2,z21);

  ratio_y = (y - y1)/(y2 - y1);
  ratio_x = (x - x1)/(x2 - x1);
  return (1-ratio_x)*(1-ratio_y)*z11 + ratio_x*(1-ratio_y)*z21
    + ratio_x*ratio_y*z22         + (1-ratio_x)*ratio_y*z12;
} /* Table_Interp2d */

/* end of read_table-lib.c */
#endif // READ_TABLE_LIB_C
#line 140 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp"


  #ifndef SOURCE_GEN_DEF
  #define SOURCE_GEN_DEF
  /*******************************************************************************
   * str_dup_numeric: replaces non 'valid name' chars with spaces
   *******************************************************************************/
  char*
  str_dup_numeric (char* orig) {
    long i;

    if (!orig || !strlen (orig))
      return (NULL);

    for (i = 0; i < strlen (orig); i++) {
      if ((orig[i] > 122) || (orig[i] < 32) || (strchr ("!\"#$%&'()*,:;<=>?@[\\]^`/ ", orig[i]) != NULL)) {
        orig[i] = ' ';
      }
    }
    orig[i] = '\0';
    /* now skip spaces */
    for (i = 0; i < strlen (orig); i++) {
      if (*orig == ' ')
        orig++;
      else
        break;
    }

    return (orig);
  } /* str_dup_numeric */

  /* A normalised Maxwellian distribution : Integral over all l = 1 */
  #pragma acc routine seq
  double
  SG_Maxwell (double l, double temp) {
    double a = 949.0 / temp;
    return 2 * a * a * exp (-a / (l * l)) / (l * l * l * l * l);
  }
  #endif
#line 10434 "./Test_SX.c"

/* Shared user declarations for all components types 'Single_crystal'. */
#line 314 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"
  /* used for reading data table from file */

#line 1 "mccode-mesh-lib.h"
/*******************************************************************************
 *
 * McStas, neutron ray-tracing package
 *         Copyright (C) 1997-2026, All rights reserved
 *         DTU Physics, Kongens Lyngby, Denmark
 *
 * Runtime: share/mccode-mesh-lib.h
 *
 * %Identification
 * Written by: Peter Willendrup, based on the Union_mesh component (Martin Olsen,
 *             Daniel Lomholt Christensen) and interoff-lib (Reynald Arnerin,
 *             Emmanuel Farhi)
 * Date: Sep 2026
 * Origin: DTU
 *
 * Triangle-mesh geometry library: read, check, and ray-trace closed or open
 * surface meshes.
 *
 * File formats
 *   STL  ASCII and binary (binary detected from the file size, so binary files
 *        whose 80-byte header starts with "solid" are handled correctly)
 *   OFF  OFF/NOFF/COFF/CNOFF/STOFF, polygons of any size, optional per-face
 *        numbers after the vertex indices are kept as face properties
 *   PLY  ascii, binary_little_endian and binary_big_endian, any extra
 *        elements/properties are skipped; scalar face properties are kept
 *   (STEP is not supported: export the geometry as STL, OFF or PLY)
 *
 * What the library does at init
 *   - optional scaling (e.g. 1e-3 for files in mm), no re-sizing or centring
 *   - welds duplicated vertices (STL stores 3 vertices per triangle)
 *   - removes faces given more than once (all copies), e.g. the inner faces
 *     of a volumetric mesh shared by two cells
 *   - triangulates polygons (ear clipping, works for non-convex polygons)
 *   - computes unit normals, area, volume and mesh topology: number of edges,
 *     boundary / non-manifold edges, Euler characteristic, consistent
 *     orientation. Closed, consistently oriented meshes are oriented with
 *     outward normals. Edges where the surface folds back onto itself are
 *     counted (nfolded); a folded mesh is not closed.
 *   - builds a bounding volume hierarchy (BVH) so that a ray costs
 *     O(log N) instead of O(N) triangle tests, without any allocation per ray.
 *
 * Ray tracing
 *   mccode_mesh_intersect()      the MCCODE_MESH_MAX_HITS nearest intersections of a
 *                          straight line, sorted in t
 *   mccode_mesh_intersect_gravity()  the same for a parabola (e.g. under gravity)
 *   mccode_mesh_inside()         point-in-mesh test (deterministic, no random numbers)
 *   mccode_mesh_entry_exit()     first entry and exit of a line (only exit from inside)
 *   mccode_mesh_check_closed()   optional check that a mesh is closed and not folded
 *   Hits exactly on an edge or vertex shared by several triangles are
 *   reported once.
 *
 * This library is not (yet) a drop-in replacement for the Union mesh code or
 * for interoff-lib; all symbols are prefixed mccode_mesh_ / MCCODE_MESH_ so it can be used
 * together with both.
 *
 *******************************************************************************/



#ifndef MCCODE_MESH_LIB_H
  #define MCCODE_MESH_LIB_H "$Revision$"

  // barycentric tolerance for hits on edges (relative)
  #ifndef MCCODE_MESH_EPSILON
    #define MCCODE_MESH_EPSILON 1e-9
  #endif
  // vertex welding tolerance, relative to the bounding box diagonal (0: exact)
  #ifndef MCCODE_MESH_WELD_TOL
    #define MCCODE_MESH_WELD_TOL 1e-9
  #endif
  // max triangles per BVH leaf (8 measured faster than 4 for small and medium meshes)
  #ifndef MCCODE_MESH_BVH_LEAF
    #define MCCODE_MESH_BVH_LEAF 8
  #endif
  // traversal stack depth (the tree depth is limited accordingly at build)
  #ifndef MCCODE_MESH_BVH_STACK
    #define MCCODE_MESH_BVH_STACK 64
  #endif
  // size of the hit buffer of mccode_mesh_intersect. To change it from an instrument,
  // add DEPENDENCY " -DMCCODE_MESH_MAX_HITS=20 " after its DEFINE INSTRUMENT line
  #ifndef MCCODE_MESH_MAX_HITS
    #define MCCODE_MESH_MAX_HITS 50
  #endif
  #ifndef MCCODE_MESH_DISPLAY_MAX
    #define MCCODE_MESH_DISPLAY_MAX 200000
  #endif

typedef struct mccode_mesh_hit {
  double time; // position along the line: pos + time*dir
  Coords normal; // unit normal of the triangle hit (outward for closed oriented meshes)
  int tri; // triangle index (BVH order)
  int face; // index of the face (polygon) in the file, 0-based
  int in_out; // +1 entering (normal.dir < 0), -1 leaving
  int edge; // 1 when the hit is within tolerance of a triangle edge
} mccode_mesh_hit;

typedef struct mccode_mesh_node {
  Coords lo, hi; // node bounding box
  int first; // leaf: first triangle; inner node: index of left child (right = first+1)
  int count; // leaf: number of triangles; inner node: 0
} mccode_mesh_node;

typedef struct mccode_mesh_struct {
  int nverts; // number of (welded) vertices
  int ntris; // number of triangles
  int nfaces; // number of faces (polygons) in the file
  int nnodes; // number of BVH nodes
  Coords* vtx; // [nverts]
  #pragma acc shape(vtx[0 : nverts]) init_needed(nverts)
  int* tri; // [3*ntris] vertex indices, in BVH order
  #pragma acc shape(tri[0 : ntris3]) init_needed(ntris3)
  int ntris3; // = 3*ntris
  int* tri_face; // [ntris] face each triangle comes from
  #pragma acc shape(tri_face[0 : ntris]) init_needed(ntris)
  Coords* tri_normal; // [ntris] unit normals
  #pragma acc shape(tri_normal[0 : ntris]) init_needed(ntris)
  mccode_mesh_node* node; // [nnodes] BVH, node 0 is the root
  #pragma acc shape(node[0 : nnodes]) init_needed(nnodes)
  int* faceArray; // polygons as in the file: [nv i1 .. inv | nv ...]
  int faceSize;
  int nfaceprops; // per-face properties, column-major [k*nfaces+face]
  double* facePropArray;
  #pragma acc shape(facePropArray[0 : facePropSize]) init_needed(facePropSize)
  int facePropSize;
  Coords bbmin, bbmax; // bounding box
  Coords bscenter; // bounding sphere
  double bsradius;
  double length_scale; // bounding box diagonal
  double area, volume; // surface area, enclosed volume (closed meshes)
  int nedges, nboundary, nnonmanifold, ndegenerate, nwelded;
  int nduplicate; // faces given more than once (all copies removed)
  int nfolded; // edges where the surface folds back onto itself (see mccode_mesh_check_closed)
  int folded_face[2]; // faces of the first folded edge, 0-based
  int euler; // V - E + F (2 for a closed genus-0 surface)
  int closed; // every edge shared by exactly two triangles, and not folded
  int oriented; // shared edges run in opposite directions
  int flipped; // orientation was reversed to make normals point outward
  char* filename;
} mccode_mesh_struct;

  // face_props argument of mccode_mesh_init: what the component does with the
  // per-face properties of the file (numbers after the vertex indices of an
  // OFF face, scalar face properties of a PLY file)
  #define MCCODE_MESH_PROPS_IGNORE 0 // not read; nfaceprops is 0
  #define MCCODE_MESH_PROPS_OPTIONAL 1 // read when given; missing values are 0
  #define MCCODE_MESH_PROPS_REQUIRED 2 // error unless every face has properties

// int mccode_mesh_init(char *filename, double scale, int face_props, mccode_mesh_struct *mesh)
// ACTION: read an STL/OFF/PLY file and build the mesh structure.
// INPUT:  scale: multiply file coordinates (1 for m, 1e-3 for mm, 0 same as 1)
// face_props: MCCODE_MESH_PROPS_IGNORE, MCCODE_MESH_PROPS_OPTIONAL or MCCODE_MESH_PROPS_REQUIRED
// RETURN: number of triangles, 0 on error
int mccode_mesh_init (char* filename, double scale, int face_props, mccode_mesh_struct* mesh);

// int mccode_mesh_init_fit(char *filename, double xwidth, double yheight, double zdepth,
// int center, int face_props, mccode_mesh_struct *mesh)
// ACTION: as mccode_mesh_init, then resize the bounding box as off_init of interoff-lib:
// non-zero sizes set the box size along x/y/z; a single size scales all
// axes by the same factor (proportions kept). With center, the box centre
// is moved to the origin; otherwise coordinates are scaled about the origin.
// RETURN: number of triangles, 0 on error
int mccode_mesh_init_fit (char* filename, double xwidth, double yheight, double zdepth, int center, int face_props, mccode_mesh_struct* mesh);

  // int mccode_mesh_intersect(mccode_mesh_struct *mesh, Coords position, Coords direction,
  // double t_min, mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS])
  // ACTION: intersections of the line position + t*direction with the mesh, for
  // t > t_min (use -FLT_MAX for the whole line). The MCCODE_MESH_MAX_HITS hits
  // with the smallest t are stored in 'hits', sorted by increasing t.
  // When the line has more hits, the farther ones are dropped and a
  // warning (shown once) explains how to raise MCCODE_MESH_MAX_HITS.
  // RETURN: number of hits stored
  #pragma acc routine seq
int mccode_mesh_intersect (mccode_mesh_struct* mesh, Coords position, Coords direction, double t_min, mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS]);

  // int mccode_mesh_intersect_gravity(mccode_mesh_struct *mesh, Coords position,
  // Coords velocity, Coords acceleration, double t_min,
  // mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS])
  // ACTION: as mccode_mesh_intersect, for the parabola
  // position + t*velocity + t^2/2*acceleration (e.g. a neutron under
  // gravity, with acceleration in the frame of the mesh). in_out refers to
  // the velocity at the hit, velocity + t*acceleration. With a zero
  // acceleration the hits are those of mccode_mesh_intersect, to rounding.
  // RETURN: number of hits stored
  #pragma acc routine seq
int mccode_mesh_intersect_gravity (mccode_mesh_struct* mesh, Coords position, Coords velocity, Coords acceleration, double t_min, mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS]);

  // int mccode_mesh_inside(mccode_mesh_struct *mesh, Coords position)
  // ACTION: point in (closed) mesh test, parity of ray crossings along fixed
  // directions. Does not use random numbers.
  // RETURN: 1 inside, 0 outside
  #pragma acc routine seq
int mccode_mesh_inside (mccode_mesh_struct* mesh, Coords position);

  // int mccode_mesh_entry_exit(mccode_mesh_struct *mesh, Coords position, Coords velocity,
  // double *t_in, double *t_out, mccode_mesh_hit *first)
  // ACTION: path of the line position + t*velocity (t > 0) through a closed
  // mesh. Inside: t_in = 0 and t_out is the first hit. Outside: t_in is the
  // first hit and t_out the next one (the first when it is the only one).
  // Hit times are 1e-13 s past the surface, so that a particle moved there is
  // on the far side and does not hit that surface again. An open mesh counts
  // as outside. first, when not NULL, gets the first hit.
  // RETURN: 0 when the mesh is not ahead, 1 inside, 2 outside
  #pragma acc routine seq
int mccode_mesh_entry_exit (mccode_mesh_struct* mesh, Coords position, Coords velocity, double* t_in, double* t_out, mccode_mesh_hit* first);

  // int mccode_mesh_check_closed(mccode_mesh_struct *mesh)
  // ACTION: optional check for components that need a volume: the mesh must be
  // closed (every edge shared by two triangles) and must not fold back onto
  // itself (no edge whose two triangles turn back onto each other, with
  // antiparallel normals), as then inside and outside are not defined.
  // Prints the reason when the mesh does not pass.
  // RETURN: 1 when the mesh passes, 0 otherwise
int mccode_mesh_check_closed (mccode_mesh_struct* mesh);

  // per-face property number 'property' of face 'face', or fallback when it is
  // not given in the file
  #pragma acc routine seq
double mccode_mesh_face_prop (mccode_mesh_struct* mesh, int face, int property, double fallback);

// print a summary of the mesh (sizes, topology, volume)
void mccode_mesh_print_info (mccode_mesh_struct* mesh);

// draw the polygon edges (each once), or a polyhedron with mcdotrace==2
void mccode_mesh_display (mccode_mesh_struct* mesh);

// release the memory held by the mesh
void mccode_mesh_free (mccode_mesh_struct* mesh);

#endif

// end of mccode-mesh-lib.h
#line 1 "mccode-mesh-lib.c"
/*******************************************************************************
 *
 * McStas, neutron ray-tracing package
 *         Copyright (C) 1997-2026, All rights reserved
 *         DTU Physics, Kongens Lyngby, Denmark
 *
 * Runtime: share/mccode-mesh-lib.c
 *
 * %Identification
 * Written by: Peter Willendrup, based on the Union_mesh component (Martin Olsen,
 *             Daniel Lomholt Christensen) and interoff-lib (Reynald Arnerin,
 *             Emmanuel Farhi)
 * Date: Sep 2026
 * Origin: DTU
 *
 * Triangle-mesh geometry library (STL, OFF, PLY). See mccode-mesh-lib.h
 *
 *******************************************************************************/

#ifndef MCCODE_MESH_LIB_H
  #include "mccode-mesh-lib.h"
#endif

#ifndef MCCODE_MESH_LIB_C
  #define MCCODE_MESH_LIB_C "$Revision$"

  #include <ctype.h>
  #include <limits.h>
  #include <stdarg.h>
  #include <stdint.h>

  #ifdef OPENACC
    // fprintf and stderr are not available in GPU device code, so error
    // messages are sent through printf instead (as in interoff-lib)
    #define fprintf(stderr, ...) printf (__VA_ARGS__)
  #endif

// ==========================================================================
// Small helpers
// ==========================================================================

// realloc that exits on failure. A request of 0 bytes is made as 1 byte, since
// realloc(pointer, 0) may free pointer and return NULL, which would look like
// a failure.
static void*
mccode_mesh_xrealloc (void* pointer, size_t size) {
  void* result;
  if (size == 0) {
    size = 1;
  }
  result = realloc (pointer, size);
  if (!result) {
    fprintf (stderr, "Error: memory allocation of %lu bytes failed (mccode-mesh-lib)\n", (unsigned long)size);
    exit (-1);
  }
  return result;
}

// calloc of count elements of size bytes (all zero) that exits on failure
static void*
mccode_mesh_xcalloc (size_t count, size_t size) {
  void* result;
  if (count == 0) {
    count = 1;
  }
  result = calloc (count, size);
  if (!result) {
    fprintf (stderr, "Error: memory allocation of %lu elements failed (mccode-mesh-lib)\n", (unsigned long)count);
    exit (-1);
  }
  return result;
}

// 1 when extension (may be NULL) equals lower or upper, e.g. ".stl" or ".STL"
static int
mccode_mesh_is_extension (const char* extension, const char* lower, const char* upper) {
  if (!extension)
    return 0;
  if (!strcmp (extension, lower))
    return 1;
  return !strcmp (extension, upper);
}

// the unsigned 32 bit integer stored little endian in bytes[0..3]
static uint32_t
mccode_mesh_uint32_le (const unsigned char* bytes) {
  uint32_t value = (uint32_t)bytes[0];
  value |= (uint32_t)bytes[1] << 8;
  value |= (uint32_t)bytes[2] << 16;
  value |= (uint32_t)bytes[3] << 24;
  return value;
}

// One polygon of a mccode_mesh_raw: nverts pointers into mccode_mesh_raw.verts, and the
// nprops optional numbers given for it in the file (OFF: numbers after the
// vertex indices, PLY: scalar face properties), e.g. m, alpha, W of a guide
// wall as in interoff-lib.
typedef struct mccode_mesh_polygon {
  int nverts;
  Coords** verts;
  int nprops;
  double* props;
} mccode_mesh_polygon;

// Raw geometry as read from a file, before welding and triangulation.
// A file is read twice: the counting pass (counting = 1) only counts the
// vertices, polygons, polygon corners and properties. The arrays are then
// allocated with exactly these sizes and the second pass fills them.
typedef struct mccode_mesh_raw {
  int counting;
  int keep_props; // 0: per-face properties in the file are skipped
  Coords* verts;
  int nverts;
  mccode_mesh_polygon* faces;
  int nfaces;
  Coords** corners; // storage for the vertex pointers of all polygons
  int ncorners;
  double* props; // storage for the properties of all polygons
  int nprops;
  char* line; // line buffer, holds the longest line of the file
  int line_cap;
} mccode_mesh_raw;

// allocate raw->line to hold the longest line of file, from the current
// position to the end of the file. Lines of binary data longer than
// INT_MAX-1 are allowed, but only their first INT_MAX-1 characters are kept.
static void
mccode_mesh_alloc_line (FILE* file, mccode_mesh_raw* raw) {
  long start = ftell (file);
  long length = 0;
  long longest = 0;
  int character = fgetc (file);
  while (character != EOF) {
    if (character == '\n') {
      if (length > longest)
        longest = length;
      length = 0;
    } else {
      length++;
    }
    character = fgetc (file);
  }
  if (length > longest)
    longest = length;
  if (longest > INT_MAX - 1)
    longest = INT_MAX - 1;
  fseek (file, start, SEEK_SET);
  raw->line_cap = (int)longest + 1;
  raw->line = mccode_mesh_xrealloc (NULL, raw->line_cap);
}

// true when file can still be read: no fscanf after EOF or a read error
static int
mccode_mesh_scan (FILE* file) {
  return !feof (file) && !ferror (file);
}

// read the rest of the current line of file into raw->line (without '\n').
// Returns the line length, -1 at EOF with nothing read.
static int
mccode_mesh_readline (FILE* file, mccode_mesh_raw* raw) {
  int length = 0;
  int character;
  if (!raw->line) {
    mccode_mesh_alloc_line (file, raw);
  }
  character = fgetc (file);
  while (character != EOF && character != '\n') {
    if (length < raw->line_cap - 1) {
      raw->line[length] = (char)character;
      length++;
    }
    character = fgetc (file);
  }
  raw->line[length] = '\0';
  if (character == EOF && length == 0)
    return -1;
  return length;
}

// append the vertex (x, y, z) to raw (only counted in the counting pass)
static void
mccode_mesh_raw_vertex (mccode_mesh_raw* raw, double x, double y, double z) {
  if (!raw->counting) {
    raw->verts[raw->nverts] = coords_set (x, y, z);
  }
  raw->nverts++;
}

// start a new polygon with vertex_count corners. Returns the array where the
// reader stores its vertex_count vertex pointers, NULL in the counting pass.
static Coords**
mccode_mesh_raw_face (mccode_mesh_raw* raw, int vertex_count) {
  Coords** corners = NULL;
  if (!raw->counting) {
    mccode_mesh_polygon* face = &raw->faces[raw->nfaces];
    face->nverts = vertex_count;
    face->verts = &raw->corners[raw->ncorners];
    face->nprops = 0;
    face->props = &raw->props[raw->nprops];
    corners = face->verts;
  }
  raw->nfaces++;
  raw->ncorners += vertex_count;
  return corners;
}

// append one property value to the most recently started polygon
// (ignored when raw->keep_props is 0)
static void
mccode_mesh_raw_prop (mccode_mesh_raw* raw, double value) {
  if (!raw->keep_props)
    return;
  if (!raw->counting) {
    raw->props[raw->nprops] = value;
    raw->faces[raw->nfaces - 1].nprops++;
  }
  raw->nprops++;
}

// after the counting pass: allocate the arrays with the counted sizes and
// reset the counts for the filling pass
static void
mccode_mesh_raw_alloc (mccode_mesh_raw* raw) {
  raw->verts = mccode_mesh_xrealloc (NULL, raw->nverts * sizeof (Coords));
  raw->faces = mccode_mesh_xrealloc (NULL, raw->nfaces * sizeof (mccode_mesh_polygon));
  raw->corners = mccode_mesh_xrealloc (NULL, raw->ncorners * sizeof (Coords*));
  raw->props = mccode_mesh_xrealloc (NULL, raw->nprops * sizeof (double));
  raw->nverts = 0;
  raw->nfaces = 0;
  raw->ncorners = 0;
  raw->nprops = 0;
  raw->counting = 0;
}

// free the arrays held by raw and reset it to an empty mccode_mesh_raw
// (raw itself is not freed, it lives on the caller's stack)
static void
mccode_mesh_raw_free (mccode_mesh_raw* raw) {
  free (raw->verts);
  free (raw->faces);
  free (raw->corners);
  free (raw->props);
  free (raw->line);
  memset (raw, 0, sizeof (mccode_mesh_raw));
}

// ==========================================================================
// OFF reader
// ==========================================================================

// 1 when index is a whole number in [0, count), else 0
static int
mccode_mesh_valid_index (double index, long count) {
  if (index < 0)
    return 0;
  if (index >= count)
    return 0;
  return index == floor (index);
}

// read an OFF file (also COFF, NOFF, STOFF, ...) into raw.
// Returns 1 on success, 0 on error (with a message).
static int
mccode_mesh_read_off (FILE* file, char* filename, mccode_mesh_raw* raw) {
  int length;
  long nvertices = 0;
  long nfaces = 0;
  long i;
  int extra = 0;
  int is_off;
  char* header; // the header line without leading blanks, e.g. "COFF 8 6 0"
  char* keyword; // the "OFF" in header, after any S/T/C/N prefix letters
  char* text = NULL; // a line without leading blanks

  // skip blank lines before the header
  length = mccode_mesh_readline (file, raw);
  while (length >= 0 && strspn (raw->line, " \t\r") == (size_t)length) {
    length = mccode_mesh_readline (file, raw);
  }
  if (length < 0) {
    fprintf (stderr, "Error: empty file %s (mccode-mesh-lib)\n", filename);
    return 0;
  }
  header = raw->line + strspn (raw->line, " \t");
  keyword = header;
  while (*keyword && strchr ("STCN", *keyword)) {
    keyword++;
  }
  // "OFF" must be followed by the end of the word
  is_off = !strncmp (keyword, "OFF", 3);
  if (is_off && keyword[3]) {
    is_off = isspace ((unsigned char)keyword[3]);
  }
  if (!is_off) {
    fprintf (stderr, "Error: %s: header '%s' is not a supported OFF header (mccode-mesh-lib)\n", filename, header);
    return 0;
  }
  // prefixed headers (COFF, NOFF, ...) have extra numbers after each vertex
  extra = (keyword != header);
  // the counts are either on the header line or on the next non-comment line
  if (sscanf (keyword + 3, "%ld %ld", &nvertices, &nfaces) != 2) {
    for (length = mccode_mesh_readline (file, raw); length >= 0; length = mccode_mesh_readline (file, raw)) {
      text = raw->line + strspn (raw->line, " \t\r");
      if (text[0] != '#' && text[0] != '\0')
        break;
    }
    if (length < 0 || sscanf (text, "%ld %ld", &nvertices, &nfaces) != 2) {
      fprintf (stderr, "Error: %s: can not read the numbers of vertices and faces (mccode-mesh-lib)\n", filename);
      return 0;
    }
  }
  if (nvertices <= 0 || nfaces <= 0) {
    fprintf (stderr, "Error: %s defines %ld vertices and %ld faces (mccode-mesh-lib)\n", filename, nvertices, nfaces);
    return 0;
  }
  for (i = 0; i < nvertices; i++) {
    double x, y, z;
    int result = mccode_mesh_scan (file) ? fscanf (file, "%lg %lg %lg", &x, &y, &z) : EOF;
    // fscanf returns 0 on a non-number, i.e. a comment line: skip it
    while (result == 0) {
      mccode_mesh_readline (file, raw);
      result = mccode_mesh_scan (file) ? fscanf (file, "%lg %lg %lg", &x, &y, &z) : EOF;
    }
    if (result != 3) {
      fprintf (stderr, "Error: %s: can not read vertex %ld (mccode-mesh-lib)\n", filename, i);
      return 0;
    }
    if (extra) {
      mccode_mesh_readline (file, raw);
    }
    mccode_mesh_raw_vertex (raw, x, y, z);
  }
  for (i = 0; i < nfaces; i++) {
    int count, j;
    double index;
    Coords** corners;
    int result = mccode_mesh_scan (file) ? fscanf (file, "%d", &count) : EOF;
    while (result == 0) {
      mccode_mesh_readline (file, raw);
      result = mccode_mesh_scan (file) ? fscanf (file, "%d", &count) : EOF;
    }
    if (result != 1 || count < 1) {
      fprintf (stderr, "Error: %s: can not read face %ld (mccode-mesh-lib)\n", filename, i);
      return 0;
    }
    corners = mccode_mesh_raw_face (raw, count);
    for (j = 0; j < count; j++) {
      int valid = (mccode_mesh_scan (file) && fscanf (file, "%lg", &index) == 1);
      if (valid) {
        valid = mccode_mesh_valid_index (index, nvertices);
      }
      if (!valid) {
        fprintf (stderr, "Error: %s: invalid vertex index #%d of face %ld (mccode-mesh-lib)\n", filename, j, i);
        return 0;
      }
      if (corners) {
        corners[j] = &raw->verts[(int)index];
      }
    }
    // optional per-face numbers until the end of the line or a '#' comment
    if (mccode_mesh_readline (file, raw) > 0) {
      char* position = raw->line;
      char* end;
      char* hash = strchr (raw->line, '#');
      double value;
      if (hash) {
        *hash = '\0';
      }
      value = strtod (position, &end);
      while (end != position) {
        mccode_mesh_raw_prop (raw, value);
        position = end;
        value = strtod (position, &end);
      }
    }
  }
  return 1;
}

// ==========================================================================
// STL reader
// ==========================================================================

// read an ASCII or binary STL file into raw.
// Returns 1 on success, 0 on error (with a message).
static int
mccode_mesh_read_stl (char* filename, mccode_mesh_raw* raw) {
  FILE* file = Open_File (filename, "rb", NULL);
  unsigned char head[84];
  long size;
  long ntriangles = 0;
  long i;
  int binary = 0;
  if (!file)
    return 0;
  fseek (file, 0, SEEK_END);
  size = ftell (file);
  fseek (file, 0, SEEK_SET);
  if (size >= 84 && fread (head, 1, 84, file) == 84) {
    ntriangles = (long)mccode_mesh_uint32_le (head + 80);
    // binary when the size matches exactly, whatever the header says
    if (size == 84 + 50 * ntriangles) {
      binary = 1;
    } else {
      int k = 0;
      while (k < 80 && isspace (head[k])) {
        k++;
      }
      if (strncmp ((char*)head + k, "solid", 5)) {
        fprintf (stderr,
                 "Error: %s is neither an ASCII STL nor a binary STL of consistent size "
                 "(%ld bytes for %ld triangles) (mccode-mesh-lib)\n",
                 filename, size, ntriangles);
        fclose (file);
        return 0;
      }
    }
  }
  if (binary) {
    for (i = 0; i < ntriangles; i++) {
      unsigned char record[50];
      int k;
      float xyz[9];
      Coords** corners;
      if (fread (record, 1, 50, file) != 50) {
        fprintf (stderr, "Error: %s: truncated binary STL at triangle %ld (mccode-mesh-lib)\n", filename, i);
        fclose (file);
        return 0;
      }
      // little endian float32 coordinates, after the normal
      for (k = 0; k < 9; k++) {
        uint32_t bits = mccode_mesh_uint32_le (record + 12 + 4 * k);
        memcpy (&xyz[k], &bits, 4);
      }
      corners = mccode_mesh_raw_face (raw, 3);
      for (k = 0; k < 3; k++) {
        mccode_mesh_raw_vertex (raw, xyz[3 * k], xyz[3 * k + 1], xyz[3 * k + 2]);
        if (corners) {
          corners[k] = &raw->verts[raw->nverts - 1];
        }
      }
    }
  } else {
    int nloop = 0;
    int first = 0;
    fseek (file, 0, SEEK_SET);
    while (mccode_mesh_readline (file, raw) >= 0) {
      char* text = raw->line + strspn (raw->line, " \t");
      if (!strncmp (text, "outer", 5)) {
        first = raw->nverts;
        nloop = 0;
      } else if (!strncmp (text, "vertex", 6)) {
        double x, y, z;
        if (sscanf (text + 6, "%lg %lg %lg", &x, &y, &z) != 3) {
          fprintf (stderr, "Error: %s: bad vertex line '%s' (mccode-mesh-lib)\n", filename, text);
          fclose (file);
          return 0;
        }
        mccode_mesh_raw_vertex (raw, x, y, z);
        nloop++;
      } else if (!strncmp (text, "endloop", 7)) {
        if (nloop >= 1) {
          int k;
          Coords** corners = mccode_mesh_raw_face (raw, nloop);
          if (corners) {
            for (k = 0; k < nloop; k++) {
              corners[k] = &raw->verts[first + k];
            }
          }
        }
        nloop = 0;
      }
    }
    if (!raw->nfaces) {
      fprintf (stderr, "Error: %s: no facets found in ASCII STL (mccode-mesh-lib)\n", filename);
      fclose (file);
      return 0;
    }
  }
  fclose (file);
  return 1;
}

// ==========================================================================
// PLY reader (ascii and binary)
// ==========================================================================

typedef struct mccode_mesh_ply_prop {
  char name[64];
  int type; // scalar type, or item type for lists
  int list; // 1 for list properties
  int count_type; // count type for lists
} mccode_mesh_ply_prop;

typedef struct mccode_mesh_ply_elem {
  char name[64];
  long count;
  int nprop;
  mccode_mesh_ply_prop prop[32];
} mccode_mesh_ply_elem;

// type codes: size in bytes, sign/float encoded
enum { GMP_I8 = 1, GMP_U8, GMP_I16, GMP_U16, GMP_I32, GMP_U32, GMP_F32, GMP_F64 };

// type code of a PLY type name, 0 when unknown
static int
mccode_mesh_ply_type (const char* name) {
  if (!strcmp (name, "char") || !strcmp (name, "int8"))
    return GMP_I8;
  if (!strcmp (name, "uchar") || !strcmp (name, "uint8"))
    return GMP_U8;
  if (!strcmp (name, "short") || !strcmp (name, "int16"))
    return GMP_I16;
  if (!strcmp (name, "ushort") || !strcmp (name, "uint16"))
    return GMP_U16;
  if (!strcmp (name, "int") || !strcmp (name, "int32"))
    return GMP_I32;
  if (!strcmp (name, "uint") || !strcmp (name, "uint32"))
    return GMP_U32;
  if (!strcmp (name, "float") || !strcmp (name, "float32"))
    return GMP_F32;
  if (!strcmp (name, "double") || !strcmp (name, "float64"))
    return GMP_F64;
  return 0;
}

// size in bytes of a value of the given type code
static int
mccode_mesh_ply_size (int type) {
  if (type <= GMP_U8)
    return 1;
  if (type <= GMP_U16)
    return 2;
  if (type <= GMP_F32)
    return 4;
  return 8;
}

// format code of a PLY format name: 0 ascii, 1 binary little endian,
// 2 binary big endian, -1 when unknown
static int
mccode_mesh_ply_format (const char* name) {
  if (!strcmp (name, "ascii"))
    return 0;
  if (!strcmp (name, "binary_little_endian"))
    return 1;
  if (!strcmp (name, "binary_big_endian"))
    return 2;
  return -1;
}

// read one value of the given type code from file into *value, in the given
// format code (see mccode_mesh_ply_format). Returns 1 on success, 0 on error.
static int
mccode_mesh_ply_value (FILE* file, int format, int type, double* value) {
  unsigned char bytes[8];
  int size = mccode_mesh_ply_size (type);
  int k;
  uint16_t one = 1;
  unsigned char first_byte;
  int host_little_endian;
  int file_big_endian = (format == 2);
  if (format == 0)
    return fscanf (file, "%lg", value) == 1;
  if ((int)fread (bytes, 1, size, file) != size)
    return 0;
  memcpy (&first_byte, &one, 1);
  host_little_endian = (first_byte == 1);
  // reverse the bytes when the file and host byte orders differ
  if (file_big_endian == host_little_endian) {
    for (k = 0; k < size / 2; k++) {
      unsigned char swap = bytes[k];
      bytes[k] = bytes[size - 1 - k];
      bytes[size - 1 - k] = swap;
    }
  }
  switch (type) {
  case GMP_I8:
    *value = (double)(int8_t)bytes[0];
    break;
  case GMP_U8:
    *value = (double)bytes[0];
    break;
  case GMP_I16: {
    int16_t number;
    memcpy (&number, bytes, 2);
    *value = number;
    break;
  }
  case GMP_U16: {
    uint16_t number;
    memcpy (&number, bytes, 2);
    *value = number;
    break;
  }
  case GMP_I32: {
    int32_t number;
    memcpy (&number, bytes, 4);
    *value = number;
    break;
  }
  case GMP_U32: {
    uint32_t number;
    memcpy (&number, bytes, 4);
    *value = number;
    break;
  }
  case GMP_F32: {
    float number;
    memcpy (&number, bytes, 4);
    *value = number;
    break;
  }
  case GMP_F64: {
    double number;
    memcpy (&number, bytes, 8);
    *value = number;
    break;
  }
  default:
    return 0;
  }
  return 1;
}

// read an ASCII or binary PLY file into raw.
// Returns 1 on success, 0 on error (with a message).
static int
mccode_mesh_read_ply (FILE* file, char* filename, mccode_mesh_raw* raw) {
  mccode_mesh_ply_elem elements[16];
  int nelements = 0;
  int format = -1;
  int e;
  long nvertices = -1;
  while (mccode_mesh_readline (file, raw) >= 0) {
    char a[64] = "", b[64] = "", c[64] = "", d[64] = "";
    int nwords = sscanf (raw->line, "%63s %63s %63s %63s", a, b, c, d);
    if (nwords < 1)
      continue;
    if (!strcmp (a, "end_header"))
      break;
    if (!strcmp (a, "format")) {
      format = mccode_mesh_ply_format (b);
      if (format < 0) {
        fprintf (stderr, "Error: %s: unknown PLY format '%s' (mccode-mesh-lib)\n", filename, b);
        return 0;
      }
    } else if (!strcmp (a, "element")) {
      mccode_mesh_ply_elem* element;
      if (nelements >= 16) {
        fprintf (stderr, "Error: %s: too many PLY elements (mccode-mesh-lib)\n", filename);
        return 0;
      }
      element = &elements[nelements];
      snprintf (element->name, sizeof (element->name), "%s", b);
      element->count = atol (c);
      element->nprop = 0;
      nelements++;
    } else if (!strcmp (a, "property") && nelements) {
      mccode_mesh_ply_elem* element = &elements[nelements - 1];
      mccode_mesh_ply_prop* property;
      int unknown_type;
      if (element->nprop >= 32) {
        fprintf (stderr, "Error: %s: too many PLY properties (mccode-mesh-lib)\n", filename);
        return 0;
      }
      property = &element->prop[element->nprop];
      element->nprop++;
      if (!strcmp (b, "list")) {
        char name[64] = "";
        property->list = 1;
        property->count_type = mccode_mesh_ply_type (c);
        property->type = mccode_mesh_ply_type (d);
        sscanf (raw->line, "%*s %*s %*s %*s %63s", name);
        strcpy (property->name, name);
      } else {
        property->list = 0;
        property->count_type = 0;
        property->type = mccode_mesh_ply_type (b);
        snprintf (property->name, sizeof (property->name), "%s", c);
      }
      unknown_type = !property->type;
      if (property->list && !property->count_type) {
        unknown_type = 1;
      }
      if (unknown_type) {
        fprintf (stderr, "Error: %s: unknown PLY property type in '%s' (mccode-mesh-lib)\n", filename, raw->line);
        return 0;
      }
    }
  }
  if (format < 0) {
    fprintf (stderr, "Error: %s: PLY format line missing (mccode-mesh-lib)\n", filename);
    return 0;
  }

  for (e = 0; e < nelements; e++) {
    mccode_mesh_ply_elem* element = &elements[e];
    int is_vertex = !strcmp (element->name, "vertex");
    int is_face = !strcmp (element->name, "face");
    int x_index = -1, y_index = -1, z_index = -1, list_index = -1, k;
    long i;
    if (is_vertex) {
      int has_xyz;
      for (k = 0; k < element->nprop; k++) {
        if (!strcmp (element->prop[k].name, "x"))
          x_index = k;
        if (!strcmp (element->prop[k].name, "y"))
          y_index = k;
        if (!strcmp (element->prop[k].name, "z"))
          z_index = k;
      }
      has_xyz = (x_index >= 0 && y_index >= 0);
      if (z_index < 0) {
        has_xyz = 0;
      }
      if (!has_xyz) {
        fprintf (stderr, "Error: %s: PLY vertex without x y z (mccode-mesh-lib)\n", filename);
        return 0;
      }
      nvertices = element->count;
    }
    if (is_face) {
      // the vertex list is "vertex_indices" or "vertex_index", else the first list
      for (k = 0; k < element->nprop; k++) {
        const char* name = element->prop[k].name;
        int is_index_list = (!strcmp (name, "vertex_indices") || !strcmp (name, "vertex_index"));
        if (!element->prop[k].list)
          continue;
        if (list_index < 0 || is_index_list)
          list_index = k;
      }
      if (list_index < 0) {
        fprintf (stderr, "Error: %s: PLY face without vertex list (mccode-mesh-lib)\n", filename);
        return 0;
      }
      if (nvertices < 0) {
        fprintf (stderr, "Error: %s: PLY faces before vertices (mccode-mesh-lib)\n", filename);
        return 0;
      }
    }
    for (i = 0; i < element->count; i++) {
      double xyz[3] = { 0, 0, 0 };
      double scalars[32];
      int nscalars = 0;
      for (k = 0; k < element->nprop; k++) {
        mccode_mesh_ply_prop* property = &element->prop[k];
        double value;
        if (property->list) {
          long nitems, j;
          if (!mccode_mesh_ply_value (file, format, property->count_type, &value))
            goto truncated;
          nitems = (long)value;
          if (is_face && k == list_index) {
            Coords** corners = mccode_mesh_raw_face (raw, (int)nitems);
            for (j = 0; j < nitems; j++) {
              if (!mccode_mesh_ply_value (file, format, property->type, &value))
                goto truncated;
              if (value < 0 || value >= nvertices) {
                fprintf (stderr, "Error: %s: invalid vertex index %g in face %ld (mccode-mesh-lib)\n", filename, value, i);
                return 0;
              }
              if (corners) {
                corners[j] = &raw->verts[(int)value];
              }
            }
          } else {
            for (j = 0; j < nitems; j++) {
              if (!mccode_mesh_ply_value (file, format, property->type, &value))
                goto truncated;
            }
          }
        } else {
          if (!mccode_mesh_ply_value (file, format, property->type, &value))
            goto truncated;
          if (is_vertex) {
            if (k == x_index) {
              xyz[0] = value;
            } else if (k == y_index) {
              xyz[1] = value;
            } else if (k == z_index) {
              xyz[2] = value;
            }
          }
          if (is_face) {
            // scalar face property (e.g. colour, m value)
            scalars[nscalars] = value;
            nscalars++;
          }
        }
      }
      if (is_vertex) {
        mccode_mesh_raw_vertex (raw, xyz[0], xyz[1], xyz[2]);
      }
      if (is_face) {
        for (k = 0; k < nscalars; k++) {
          mccode_mesh_raw_prop (raw, scalars[k]);
        }
      }
    }
  }
  return 1;
truncated:
  fprintf (stderr, "Error: %s: PLY data truncated or unreadable (mccode-mesh-lib)\n", filename);
  return 0;
}

// ==========================================================================
// Hash for vertex welding and edges
// ==========================================================================

// 64 bit hash finaliser (MurmurHash3 fmix64)
static uint64_t
mccode_mesh_mix (uint64_t hash) {
  hash ^= hash >> 33;
  hash *= 0xff51afd7ed558ccdULL;
  hash ^= hash >> 33;
  hash *= 0xc4ceb9fe1a85ec53ULL;
  hash ^= hash >> 33;
  return hash;
}

// edge table entry: undirected edge (a < b), number of uses n, direction sum
// dir (+1 per use as a->b, -1 per use as b->a) and the first two triangles
typedef struct mccode_mesh_edge {
  int a, b;
  int n;
  int dir;
  int t0, t1;
} mccode_mesh_edge;

// open addressing hash table of edges: cap entries (a power of 2), n used
typedef struct mccode_mesh_etab {
  mccode_mesh_edge* e;
  int cap, n;
} mccode_mesh_etab;

// allocate an empty edge table for up to nedges edges, at most about half
// full so that the probe sequences stay short
static void
mccode_mesh_etab_alloc (mccode_mesh_etab* table, int nedges) {
  table->cap = 16;
  while (table->cap < 2 * nedges + 16) {
    table->cap *= 2;
  }
  table->e = mccode_mesh_xcalloc (table->cap, sizeof (mccode_mesh_edge));
  table->n = 0;
}

// the entry of the undirected edge (vertex_a, vertex_b) in table, added
// with n = 0 when the edge is not in the table yet
static mccode_mesh_edge*
mccode_mesh_edge_get (mccode_mesh_etab* table, int vertex_a, int vertex_b) {
  int low = vertex_a;
  int high = vertex_b;
  uint64_t hash;
  int i;
  mccode_mesh_edge* edge;
  if (vertex_b < vertex_a) {
    low = vertex_b;
    high = vertex_a;
  }
  hash = mccode_mesh_mix ((uint64_t)low * 0x9E3779B97F4A7C15ULL ^ (uint64_t)high);
  i = (int)(hash & (uint64_t)(table->cap - 1));
  while (table->e[i].n) {
    if (table->e[i].a == low && table->e[i].b == high)
      return &table->e[i];
    i = (i + 1) & (table->cap - 1);
  }
  edge = &table->e[i];
  edge->a = low;
  edge->b = high;
  edge->dir = 0;
  edge->t0 = -1;
  edge->t1 = -1;
  table->n++;
  return edge;
}

// build the edge table of the ntriangles triangles in triangles[3*ntriangles]
static void
mccode_mesh_etab_build (mccode_mesh_etab* table, int* triangles, int ntriangles) {
  int i, k;
  mccode_mesh_etab_alloc (table, 3 * ntriangles);
  for (i = 0; i < ntriangles; i++) {
    for (k = 0; k < 3; k++) {
      int a = triangles[3 * i + k];
      int b = triangles[3 * i + (k + 1) % 3];
      mccode_mesh_edge* edge = mccode_mesh_edge_get (table, a, b);
      if (edge->n == 0) {
        edge->t0 = i;
      } else if (edge->n == 1) {
        edge->t1 = i;
      }
      edge->n++;
      if (a < b) {
        edge->dir += 1;
      } else {
        edge->dir -= 1;
      }
    }
  }
}

// ==========================================================================
// Geometry helpers
// ==========================================================================

// normal of the polygon vertices[indices[0..count-1]] by Newell's method,
// right-handed with respect to the vertex order; its length is twice the area
static Coords
mccode_mesh_newell (Coords* vertices, int* indices, int count) {
  Coords normal = coords_set (0, 0, 0);
  int i;
  int previous = count - 1;
  for (i = 0; i < count; i++) {
    Coords a = vertices[indices[i]];
    Coords b = vertices[indices[previous]];
    normal.x += (b.y - a.y) * (a.z + b.z);
    normal.y += (b.z - a.z) * (a.x + b.x);
    normal.z += (b.x - a.x) * (a.y + b.y);
    previous = i;
  }
  return normal;
}

// append the triangle (a, b, c) to triangles, which has room for it
static void
mccode_mesh_add_triangle (int* triangles, int* triangle_count, int a, int b, int c) {
  int n = *triangle_count;
  triangles[3 * n] = a;
  triangles[3 * n + 1] = b;
  triangles[3 * n + 2] = c;
  (*triangle_count)++;
}

// twice the signed area of the 2D triangle (a, b, point) with coordinates
// x[], y[]: positive when point lies to the left of the edge a->b
static double
mccode_mesh_turn (double* x, double* y, int a, int b, int point) {
  return (x[b] - x[a]) * (y[point] - y[a]) - (y[b] - y[a]) * (x[point] - x[a]);
}

// ear-clipping triangulation of the polygon vertices[indices[0..count-1]]
// (welded, no repeats). Appends the triangles to *triangles, of *capacity
// triangles, grown as needed. Returns the number of triangles added.
static int
mccode_mesh_triangulate (Coords* vertices, int* indices, int count, int** triangles, int* triangle_count, int* capacity) {
  int added = 0;
  int i;
  if (count < 3)
    return 0;
  if (*triangle_count + count > *capacity) {
    if (*capacity == 0) {
      *capacity = 4096;
    }
    while (*triangle_count + count > *capacity) {
      *capacity *= 2;
    }
    *triangles = mccode_mesh_xrealloc (*triangles, 3 * (*capacity) * sizeof (int));
  }
  if (count == 3) {
    mccode_mesh_add_triangle (*triangles, triangle_count, indices[0], indices[1], indices[2]);
    return 1;
  }
  {
    Coords normal = mccode_mesh_newell (vertices, indices, count);
    double ax = fabs (normal.x);
    double ay = fabs (normal.y);
    double az = fabs (normal.z);
    double sign;
    int px, py; // the two coordinates of the projection plane
    int remaining = count;
    int guard = 0;
    int* corner = mccode_mesh_xrealloc (NULL, count * sizeof (int)); // corners not clipped yet
    double* X = mccode_mesh_xrealloc (NULL, count * sizeof (double));
    double* Y = mccode_mesh_xrealloc (NULL, count * sizeof (double));
    // project on the plane most perpendicular to the normal
    if (az >= ax && az >= ay) {
      px = 0;
      py = 1;
      sign = normal.z;
    } else if (ay >= ax) {
      px = 2;
      py = 0;
      sign = normal.y;
    } else {
      px = 1;
      py = 2;
      sign = normal.x;
    }
    if (sign >= 0) {
      sign = 1;
    } else {
      sign = -1;
    }
    for (i = 0; i < count; i++) {
      Coords p = vertices[indices[i]];
      double xyz[3] = { p.x, p.y, p.z };
      X[i] = xyz[px];
      Y[i] = xyz[py];
      corner[i] = i;
    }
    while (remaining > 3 && guard < 2 * count * count) {
      int found = 0;
      for (i = 0; i < remaining && !found; i++) {
        int ia = corner[(i + remaining - 1) % remaining];
        int ib = corner[i];
        int ic = corner[(i + 1) % remaining];
        int j;
        // reflex or flat corner
        if (mccode_mesh_turn (X, Y, ia, ib, ic) * sign <= 0)
          continue;
        // no other vertex inside the ear
        for (j = 0; j < remaining; j++) {
          int ip = corner[j];
          int inside;
          if (ip == ia || ip == ib)
            continue;
          if (ip == ic)
            continue;
          inside = (mccode_mesh_turn (X, Y, ia, ib, ip) * sign >= 0 && mccode_mesh_turn (X, Y, ib, ic, ip) * sign >= 0);
          if (inside && mccode_mesh_turn (X, Y, ic, ia, ip) * sign >= 0)
            break;
        }
        if (j < remaining)
          continue;
        mccode_mesh_add_triangle (*triangles, triangle_count, indices[ia], indices[ib], indices[ic]);
        added++;
        for (j = i; j < remaining - 1; j++) {
          corner[j] = corner[j + 1];
        }
        remaining--;
        found = 1;
      }
      // self-intersecting / degenerate: fan the rest
      if (!found)
        break;
      guard++;
    }
    for (i = 1; i + 1 < remaining; i++) {
      mccode_mesh_add_triangle (*triangles, triangle_count, indices[corner[0]], indices[corner[i]], indices[corner[i + 1]]);
      added++;
    }
    free (corner);
    free (X);
    free (Y);
  }
  return added;
}

// integer key of point for welding: the coordinates rounded to multiples of
// tolerance, or the bits of the coordinates when tolerance is 0
static void
mccode_mesh_quantize (Coords point, double tolerance, int64_t key[3]) {
  if (tolerance > 0) {
    key[0] = (int64_t)llround (point.x / tolerance);
    key[1] = (int64_t)llround (point.y / tolerance);
    key[2] = (int64_t)llround (point.z / tolerance);
  } else {
    memcpy (&key[0], &point.x, 8);
    memcpy (&key[1], &point.y, 8);
    memcpy (&key[2], &point.z, 8);
  }
}

// reverse the vertex order (and the normal) of a triangle of mesh
static void
mccode_mesh_flip_triangle (mccode_mesh_struct* mesh, int triangle) {
  int swap = mesh->tri[3 * triangle + 1];
  mesh->tri[3 * triangle + 1] = mesh->tri[3 * triangle + 2];
  mesh->tri[3 * triangle + 2] = swap;
  mesh->tri_normal[triangle] = coords_scale (mesh->tri_normal[triangle], -1);
}

// 1 when a triangle of mesh runs along the edge from -> to in this direction
static int
mccode_mesh_tri_has_edge (mccode_mesh_struct* mesh, int triangle, int from, int to) {
  int k;
  for (k = 0; k < 3; k++) {
    if (mesh->tri[3 * triangle + k] == from && mesh->tri[3 * triangle + (k + 1) % 3] == to)
      return 1;
  }
  return 0;
}

// the vertex of mesh farthest from point, and its distance in *distance
static Coords
mccode_mesh_farthest_vertex (mccode_mesh_struct* mesh, Coords point, double* distance) {
  Coords farthest = point;
  int i;
  *distance = -1;
  for (i = 0; i < mesh->nverts; i++) {
    double d = coords_len (coords_sub (mesh->vtx[i], point));
    if (d > *distance) {
      *distance = d;
      farthest = mesh->vtx[i];
    }
  }
  return farthest;
}

// polygons as sorted vertex lists ([n i1 .. in] at mccode_mesh_sort_key_start[face]),
// used by mccode_mesh_cmp_faces while sorting with qsort
static int* mccode_mesh_sort_keys;
static int* mccode_mesh_sort_key_start;

// qsort comparison of two polygon numbers by their sorted vertex lists:
// the number of vertices first, then the vertices in order
static int
mccode_mesh_cmp_faces (const void* first, const void* second) {
  const int* first_key = &mccode_mesh_sort_keys[mccode_mesh_sort_key_start[*(const int*)first]];
  const int* second_key = &mccode_mesh_sort_keys[mccode_mesh_sort_key_start[*(const int*)second]];
  int k;
  if (first_key[0] < second_key[0])
    return -1;
  if (first_key[0] > second_key[0])
    return 1;
  for (k = 1; k <= first_key[0]; k++) {
    if (first_key[k] < second_key[k])
      return -1;
    if (first_key[k] > second_key[k])
      return 1;
  }
  return 0;
}

// qsort comparison of two vertex indices
static int
mccode_mesh_cmp_indices (const void* first, const void* second) {
  int first_index = *(const int*)first;
  int second_index = *(const int*)second;
  if (first_index < second_index)
    return -1;
  if (first_index > second_index)
    return 1;
  return 0;
}

// mark in duplicate[] every polygon of faces[0..size-1] (polygon i starts at
// face_start[i]) whose set of vertices is given more than once, e.g. the inner
// faces of a volumetric mesh, each shared by two cells.
// Returns the number of marked polygons.
static int
mccode_mesh_find_duplicates (int* faces, int size, int* face_start, int nfaces, char* duplicate) {
  int* keys = mccode_mesh_xrealloc (NULL, size * sizeof (int));
  int* order = mccode_mesh_xrealloc (NULL, nfaces * sizeof (int));
  int nduplicate = 0;
  int i, j, k;
  memcpy (keys, faces, size * sizeof (int));
  for (i = 0; i < nfaces; i++) {
    int* key = &keys[face_start[i]];
    qsort (key + 1, key[0], sizeof (int), mccode_mesh_cmp_indices);
    order[i] = i;
  }
  mccode_mesh_sort_keys = keys;
  mccode_mesh_sort_key_start = face_start;
  qsort (order, nfaces, sizeof (int), mccode_mesh_cmp_faces);
  i = 0;
  while (i < nfaces) {
    j = i + 1;
    while (j < nfaces && mccode_mesh_cmp_faces (&order[i], &order[j]) == 0) {
      j++;
    }
    // polygons of less than 3 vertices give no triangles anyway
    if (j - i > 1 && keys[face_start[order[i]]] >= 3) {
      for (k = i; k < j; k++) {
        duplicate[order[k]] = 1;
        nduplicate++;
      }
    }
    i = j;
  }
  free (keys);
  free (order);
  return nduplicate;
}

// ==========================================================================
// BVH build
// ==========================================================================

// centroids and axis used by mccode_mesh_cmp_cent while sorting with qsort
static Coords* mccode_mesh_sort_cent;
static int mccode_mesh_sort_axis;

// qsort comparison of two triangle numbers by the coordinate of their
// centroids along mccode_mesh_sort_axis
static int
mccode_mesh_cmp_cent (const void* first, const void* second) {
  Coords first_centroid = mccode_mesh_sort_cent[*(const int*)first];
  Coords second_centroid = mccode_mesh_sort_cent[*(const int*)second];
  double first_xyz[3] = { first_centroid.x, first_centroid.y, first_centroid.z };
  double second_xyz[3] = { second_centroid.x, second_centroid.y, second_centroid.z };
  double first_value = first_xyz[mccode_mesh_sort_axis];
  double second_value = second_xyz[mccode_mesh_sort_axis];
  if (first_value < second_value)
    return -1;
  if (first_value > second_value)
    return 1;
  return 0;
}

// grow the box [lower, upper] to contain a triangle of triangles[]
static void
mccode_mesh_box_tri (mccode_mesh_struct* mesh, int* triangles, int triangle, Coords* lower, Coords* upper) {
  int k;
  for (k = 0; k < 3; k++) {
    Coords p = mesh->vtx[triangles[3 * triangle + k]];
    if (p.x < lower->x)
      lower->x = p.x;
    if (p.y < lower->y)
      lower->y = p.y;
    if (p.z < lower->z)
      lower->z = p.z;
    if (p.x > upper->x)
      upper->x = p.x;
    if (p.y > upper->y)
      upper->y = p.y;
    if (p.z > upper->z)
      upper->z = p.z;
  }
}

// a BVH node still to be built from the triangles order[start..end-1]
typedef struct mccode_mesh_bvh_task {
  int node;
  int start;
  int end;
  int depth;
} mccode_mesh_bvh_task;

// push a node to build on the stack of *top tasks
static void
mccode_mesh_bvh_push (mccode_mesh_bvh_task* stack, int* top, int node, int start, int end, int depth) {
  stack[*top].node = node;
  stack[*top].start = start;
  stack[*top].end = end;
  stack[*top].depth = depth;
  (*top)++;
}

// build the bounding volume hierarchy of mesh (median split along the
// longest axis of the centroids) and put the triangles in BVH order
static void
mccode_mesh_build_bvh (mccode_mesh_struct* mesh) {
  int n = mesh->ntris;
  int i;
  int top = 0;
  int* order = mccode_mesh_xrealloc (NULL, n * sizeof (int));
  Coords* cent = mccode_mesh_xrealloc (NULL, n * sizeof (Coords));
  int* sorted_tri;
  int* sorted_face;
  Coords* sorted_normal;
  mccode_mesh_bvh_task stack[2 * MCCODE_MESH_BVH_STACK + 2];
  mesh->node = mccode_mesh_xrealloc (NULL, (2 * n + 1) * sizeof (mccode_mesh_node));
  for (i = 0; i < n; i++) {
    Coords a = mesh->vtx[mesh->tri[3 * i]];
    Coords b = mesh->vtx[mesh->tri[3 * i + 1]];
    Coords c = mesh->vtx[mesh->tri[3 * i + 2]];
    cent[i] = coords_set ((a.x + b.x + c.x) / 3, (a.y + b.y + c.y) / 3, (a.z + b.z + c.z) / 3);
    order[i] = i;
  }
  mesh->nnodes = 1;
  mccode_mesh_bvh_push (stack, &top, 0, 0, n, 0);
  while (top > 0) {
    mccode_mesh_bvh_task task;
    mccode_mesh_node* node;
    Coords lo = coords_set (FLT_MAX, FLT_MAX, FLT_MAX);
    Coords hi = coords_set (-FLT_MAX, -FLT_MAX, -FLT_MAX);
    Coords clo = lo; // box of the centroids
    Coords chi = hi;
    top--;
    task = stack[top];
    node = &mesh->node[task.node];
    for (i = task.start; i < task.end; i++) {
      Coords c = cent[order[i]];
      mccode_mesh_box_tri (mesh, mesh->tri, order[i], &lo, &hi);
      if (c.x < clo.x)
        clo.x = c.x;
      if (c.y < clo.y)
        clo.y = c.y;
      if (c.z < clo.z)
        clo.z = c.z;
      if (c.x > chi.x)
        chi.x = c.x;
      if (c.y > chi.y)
        chi.y = c.y;
      if (c.z > chi.z)
        chi.z = c.z;
    }
    node->lo = lo;
    node->hi = hi;
    if (task.end - task.start <= MCCODE_MESH_BVH_LEAF || task.depth >= MCCODE_MESH_BVH_STACK - 2) {
      node->first = task.start;
      node->count = (int)(task.end - task.start);
    } else {
      double dx = chi.x - clo.x;
      double dy = chi.y - clo.y;
      double dz = chi.z - clo.z;
      int mid = (task.start + task.end) / 2;
      int left = mesh->nnodes;
      if (dx >= dy && dx >= dz) {
        mccode_mesh_sort_axis = 0;
      } else if (dy >= dz) {
        mccode_mesh_sort_axis = 1;
      } else {
        mccode_mesh_sort_axis = 2;
      }
      mccode_mesh_sort_cent = cent;
      qsort (order + task.start, task.end - task.start, sizeof (int), mccode_mesh_cmp_cent);
      node->first = left;
      node->count = 0;
      mesh->nnodes += 2;
      mccode_mesh_bvh_push (stack, &top, left, task.start, mid, task.depth + 1);
      mccode_mesh_bvh_push (stack, &top, left + 1, mid, task.end, task.depth + 1);
    }
  }
  // permute the triangles into BVH order
  sorted_tri = mccode_mesh_xrealloc (NULL, 3 * n * sizeof (int));
  sorted_face = mccode_mesh_xrealloc (NULL, n * sizeof (int));
  sorted_normal = mccode_mesh_xrealloc (NULL, n * sizeof (Coords));
  for (i = 0; i < n; i++) {
    int o = order[i];
    sorted_tri[3 * i] = mesh->tri[3 * o];
    sorted_tri[3 * i + 1] = mesh->tri[3 * o + 1];
    sorted_tri[3 * i + 2] = mesh->tri[3 * o + 2];
    sorted_face[i] = mesh->tri_face[o];
    sorted_normal[i] = mesh->tri_normal[o];
  }
  free (mesh->tri);
  free (mesh->tri_face);
  free (mesh->tri_normal);
  mesh->tri = sorted_tri;
  mesh->tri_face = sorted_face;
  mesh->tri_normal = sorted_normal;
  mesh->node = mccode_mesh_xrealloc (mesh->node, mesh->nnodes * sizeof (mccode_mesh_node));
  free (order);
  free (cent);
}

// ==========================================================================
// Init
// ==========================================================================

// read filename (STL, PLY or OFF) into raw, choosing the reader from the
// extension or the first bytes. Returns 1 on success, 0 on error.
static int
mccode_mesh_read_file (char* filename, const char* extension, mccode_mesh_raw* raw) {
  FILE* file;
  char head[8] = "";
  int ok;
  if (mccode_mesh_is_extension (extension, ".stl", ".STL")) {
    return mccode_mesh_read_stl (filename, raw);
  }
  file = Open_File (filename, "rb", NULL);
  if (!file)
    return 0;
  if (fread (head, 1, 3, file) != 3) {
    fclose (file);
    fprintf (stderr, "Error: %s is empty (mccode-mesh-lib)\n", filename);
    return 0;
  }
  fseek (file, 0, SEEK_SET);
  if (!strncmp (head, "sol", 3)) {
    // STL without .stl extension
    fclose (file);
    return mccode_mesh_read_stl (filename, raw);
  }
  if (!strncmp (head, "ply", 3)) {
    ok = mccode_mesh_read_ply (file, filename, raw);
  } else {
    ok = mccode_mesh_read_off (file, filename, raw);
  }
  fclose (file);
  return ok;
}

// factors that multiply the x, y and z coordinates so that a bounding box of
// size range gets the size xwidth, yheight, zdepth, as off_init of interoff-lib.
// A zero size, or an axis where the box is flat, takes the factor of the
// other given sizes; a single given size scales all axes by the same factor.
static Coords
mccode_mesh_fit_scale (Coords range, double xwidth, double yheight, double zdepth) {
  Coords scale = coords_set (1, 1, 1);
  if (xwidth && range.x) {
    scale.x = xwidth / range.x;
    scale.y = scale.x;
    scale.z = scale.x;
  }
  if (yheight && range.y) {
    scale.y = yheight / range.y;
    scale.z = scale.y;
    if (!xwidth)
      scale.x = scale.y;
  }
  if (zdepth && range.z) {
    scale.z = zdepth / range.z;
    if (!xwidth)
      scale.x = scale.z;
    if (!yheight)
      scale.y = scale.z;
  }
  return scale;
}

// read an STL/OFF/PLY file into mesh: multiply by scale, then resize the
// bounding box to xwidth/yheight/zdepth (0: keep); with center the box centre
// is moved to the origin and the box resized about it, otherwise the
// coordinates are scaled about the origin (as off_init of interoff-lib)
static int
mccode_mesh_load (char* filename, double scale, double xwidth, double yheight, double zdepth, int center, int face_props, mccode_mesh_struct* mesh) {
  mccode_mesh_raw raw;
  const char* extension;
  int ok = 0;
  int i, k;
  int* map;

  if (!mesh || !filename)
    return 0;
  if (!strlen (filename))
    return 0;
  memset (mesh, 0, sizeof (mccode_mesh_struct));
  memset (&raw, 0, sizeof (mccode_mesh_raw));
  mesh->filename = filename;

  MPI_MASTER (printf ("Loading geometry file (STL/OFF/PLY): %s\n", filename););

  extension = strrchr (filename, '.');
  if (mccode_mesh_is_extension (extension, ".step", ".STEP") || mccode_mesh_is_extension (extension, ".stp", ".STP")) {
    fprintf (stderr, "Error: %s: STEP files are not supported, please export the geometry as STL, OFF or PLY (mccode-mesh-lib)\n", filename);
    return 0;
  }
  // counting pass, then allocate and read again to fill the arrays
  raw.counting = 1;
  raw.keep_props = (face_props != MCCODE_MESH_PROPS_IGNORE);
  ok = mccode_mesh_read_file (filename, extension, &raw);
  if (!raw.nverts || !raw.nfaces) {
    ok = 0;
  }
  if (ok) {
    mccode_mesh_raw_alloc (&raw);
    ok = mccode_mesh_read_file (filename, extension, &raw);
  }
  // a component that needs the properties gets them for every face
  if (ok && face_props == MCCODE_MESH_PROPS_REQUIRED) {
    for (i = 0; i < raw.nfaces; i++) {
      if (raw.faces[i].nprops == 0) {
        fprintf (stderr, "Error: %s: face %d has no per-face properties, which this component requires (mccode-mesh-lib)\n", filename, i);
        ok = 0;
        break;
      }
    }
  }
  if (!ok) {
    mccode_mesh_raw_free (&raw);
    return 0;
  }

  // scale, and bounding box
  if (!scale)
    scale = 1;
  mesh->bbmin = coords_set (FLT_MAX, FLT_MAX, FLT_MAX);
  mesh->bbmax = coords_set (-FLT_MAX, -FLT_MAX, -FLT_MAX);
  for (i = 0; i < raw.nverts; i++) {
    Coords* p = &raw.verts[i];
    p->x *= scale;
    p->y *= scale;
    p->z *= scale;
    if (p->x < mesh->bbmin.x)
      mesh->bbmin.x = p->x;
    if (p->x > mesh->bbmax.x)
      mesh->bbmax.x = p->x;
    if (p->y < mesh->bbmin.y)
      mesh->bbmin.y = p->y;
    if (p->y > mesh->bbmax.y)
      mesh->bbmax.y = p->y;
    if (p->z < mesh->bbmin.z)
      mesh->bbmin.z = p->z;
    if (p->z > mesh->bbmax.z)
      mesh->bbmax.z = p->z;
  }
  if (xwidth || yheight || zdepth || center) {
    Coords range = coords_sub (mesh->bbmax, mesh->bbmin);
    Coords origin = center ? coords_scale (coords_add (mesh->bbmin, mesh->bbmax), 0.5) : coords_set (0, 0, 0);
    Coords scale = mccode_mesh_fit_scale (range, xwidth, yheight, zdepth);
    for (i = 0; i < raw.nverts; i++) {
      Coords* p = &raw.verts[i];
      p->x = (p->x - origin.x) * scale.x;
      p->y = (p->y - origin.y) * scale.y;
      p->z = (p->z - origin.z) * scale.z;
    }
    mesh->bbmin = coords_set ((mesh->bbmin.x - origin.x) * scale.x, (mesh->bbmin.y - origin.y) * scale.y, (mesh->bbmin.z - origin.z) * scale.z);
    mesh->bbmax = coords_set ((mesh->bbmax.x - origin.x) * scale.x, (mesh->bbmax.y - origin.y) * scale.y, (mesh->bbmax.z - origin.z) * scale.z);
    MPI_MASTER (
      if (scale.x != scale.y || scale.x != scale.z)
        printf ("Warning: Aspect ratio of the geometry %s was modified.\n"
                "         If you want to keep the original proportions, specify only one of the dimensions.\n", filename);
      printf ("  Bounding box dimensions for geometry %s:\n", filename);
      printf ("    Length=%f (%.3f%%)\n", range.x * scale.x, scale.x * 100);
      printf ("    Width= %f (%.3f%%)\n", range.y * scale.y, scale.y * 100);
      printf ("    Depth= %f (%.3f%%)\n", range.z * scale.z, scale.z * 100););
  }
  mesh->length_scale = coords_len (coords_sub (mesh->bbmax, mesh->bbmin));
  if (mesh->length_scale <= 0)
    mesh->length_scale = 1;

  // weld vertices: identical within MCCODE_MESH_WELD_TOL*diagonal (grid rounding)
  map = mccode_mesh_xrealloc (NULL, raw.nverts * sizeof (int));
  mesh->vtx = mccode_mesh_xrealloc (NULL, raw.nverts * sizeof (Coords));
  {
    double tolerance = MCCODE_MESH_WELD_TOL * mesh->length_scale;
    int hash_cap = 16;
    int* hash_table;
    while (hash_cap < 2 * raw.nverts) {
      hash_cap *= 2;
    }
    hash_table = mccode_mesh_xrealloc (NULL, hash_cap * sizeof (int));
    for (i = 0; i < hash_cap; i++) {
      hash_table[i] = -1;
    }
    mesh->nverts = 0;
    for (i = 0; i < raw.nverts; i++) {
      Coords p = raw.verts[i];
      int64_t key[3];
      int64_t other_key[3];
      uint64_t hash;
      int slot;
      mccode_mesh_quantize (p, tolerance, key);
      hash = mccode_mesh_mix ((uint64_t)key[0] ^ mccode_mesh_mix ((uint64_t)key[1] ^ mccode_mesh_mix ((uint64_t)key[2])));
      slot = (int)(hash & (uint64_t)(hash_cap - 1));
      // probe until an empty slot or a welded vertex with the same key
      while (hash_table[slot] >= 0) {
        mccode_mesh_quantize (mesh->vtx[hash_table[slot]], tolerance, other_key);
        if (!memcmp (other_key, key, sizeof (key)))
          break;
        slot = (slot + 1) & (hash_cap - 1);
      }
      if (hash_table[slot] >= 0) {
        map[i] = hash_table[slot];
      } else {
        hash_table[slot] = mesh->nverts;
        mesh->vtx[mesh->nverts] = p;
        map[i] = mesh->nverts;
        mesh->nverts++;
      }
    }
    free (hash_table);
    mesh->nwelded = raw.nverts - mesh->nverts;
    mesh->vtx = mccode_mesh_xrealloc (mesh->vtx, mesh->nverts * sizeof (Coords));
  }

  // faces with welded indices (consecutive repeats removed)
  mesh->nfaces = raw.nfaces;
  mesh->faceArray = mccode_mesh_xrealloc (NULL, (raw.nfaces + raw.ncorners) * sizeof (int));
  {
    int* face_start = mccode_mesh_xrealloc (NULL, raw.nfaces * sizeof (int));
    char* duplicate = mccode_mesh_xcalloc (raw.nfaces, 1);
    int face_index;
    int write;
    int ntri = 0;
    int* tri = NULL;
    int* tri_face = NULL;
    int tri_cap = 0;
    mesh->faceSize = 0;
    for (face_index = 0; face_index < raw.nfaces; face_index++) {
      mccode_mesh_polygon* face = &raw.faces[face_index];
      int nn = 0;
      int start = mesh->faceSize;
      int j;
      int* out;
      face_start[face_index] = start;
      mesh->faceArray[start] = 0;
      mesh->faceSize++;
      out = &mesh->faceArray[mesh->faceSize];
      for (j = 0; j < face->nverts; j++) {
        int id = map[face->verts[j] - raw.verts];
        if (nn && out[nn - 1] == id)
          continue;
        out[nn] = id;
        nn++;
      }
      while (nn > 1 && out[nn - 1] == out[0]) {
        nn--;
      }
      mesh->faceArray[start] = nn;
      mesh->faceSize += nn;
    }
    // polygons given more than once (inner faces of a volumetric mesh) are removed
    mesh->nduplicate = mccode_mesh_find_duplicates (mesh->faceArray, mesh->faceSize, face_start, raw.nfaces, duplicate);
    // triangulation; removed polygons stay as empty polygons, so that the face
    // numbers still match the file
    write = 0;
    for (face_index = 0; face_index < raw.nfaces; face_index++) {
      int nn = (int)mesh->faceArray[face_start[face_index]];
      int before = ntri;
      int j;
      int* out;
      if (duplicate[face_index]) {
        nn = 0;
      }
      memmove (&mesh->faceArray[write + 1], &mesh->faceArray[face_start[face_index] + 1], nn * sizeof (int));
      mesh->faceArray[write] = nn;
      out = &mesh->faceArray[write + 1];
      write += nn + 1;
      if (nn >= 3) {
        mccode_mesh_triangulate (mesh->vtx, out, nn, &tri, &ntri, &tri_cap);
      }
      if (ntri > before) {
        tri_face = mccode_mesh_xrealloc (tri_face, tri_cap * sizeof (int));
        for (j = before; j < ntri; j++) {
          tri_face[j] = face_index;
        }
      }
    }
    mesh->faceSize = write;
    free (face_start);
    free (duplicate);
    mesh->tri = tri;
    mesh->tri_face = tri_face;
    mesh->ntris = ntri;
  }
  free (map);

  // per-face properties (column-major, missing values 0)
  for (i = 0; i < raw.nfaces; i++) {
    if (raw.faces[i].nprops > mesh->nfaceprops)
      mesh->nfaceprops = raw.faces[i].nprops;
  }
  if (mesh->nfaceprops) {
    mesh->facePropSize = (int)mesh->nfaceprops * raw.nfaces;
    mesh->facePropArray = mccode_mesh_xcalloc (mesh->facePropSize, sizeof (double));
    for (i = 0; i < raw.nfaces; i++) {
      for (k = 0; k < raw.faces[i].nprops; k++) {
        mesh->facePropArray[k * raw.nfaces + i] = raw.faces[i].props[k];
      }
    }
  }
  mccode_mesh_raw_free (&raw);

  // normals; drop zero-area triangles
  mesh->tri_normal = mccode_mesh_xrealloc (NULL, mesh->ntris * sizeof (Coords));
  {
    int kept = 0;
    for (i = 0; i < mesh->ntris; i++) {
      Coords a = mesh->vtx[mesh->tri[3 * i]];
      Coords b = mesh->vtx[mesh->tri[3 * i + 1]];
      Coords c = mesh->vtx[mesh->tri[3 * i + 2]];
      Coords normal = coords_xp (coords_sub (b, a), coords_sub (c, a));
      double length = coords_len (normal);
      if (length <= 1e-14 * mesh->length_scale * mesh->length_scale) {
        mesh->ndegenerate++;
        continue;
      }
      mesh->tri[3 * kept] = mesh->tri[3 * i];
      mesh->tri[3 * kept + 1] = mesh->tri[3 * i + 1];
      mesh->tri[3 * kept + 2] = mesh->tri[3 * i + 2];
      mesh->tri_face[kept] = mesh->tri_face[i];
      mesh->tri_normal[kept] = coords_scale (normal, 1 / length);
      mesh->area += length / 2;
      kept++;
    }
    mesh->ntris = kept;
  }
  if (!mesh->ntris) {
    fprintf (stderr, "Error: %s contains no valid triangles (mccode-mesh-lib)\n", filename);
    mccode_mesh_free (mesh);
    return 0;
  }

  // topology, and consistent orientation by propagation over shared edges
  {
    mccode_mesh_etab edges;
    int nused = 0;
    int* queue = mccode_mesh_xrealloc (NULL, mesh->ntris * sizeof (int));
    int* visited = mccode_mesh_xcalloc (mesh->ntris, sizeof (int));
    char* used = mccode_mesh_xcalloc (mesh->nverts, 1);
    mccode_mesh_etab_build (&edges, mesh->tri, mesh->ntris);
    // BFS: flip triangles so that shared (manifold) edges run in opposite directions
    for (i = 0; i < mesh->ntris; i++) {
      int head = 0;
      int tail = 0;
      if (visited[i])
        continue;
      visited[i] = 1;
      queue[tail] = i;
      tail++;
      while (head < tail) {
        int t = queue[head];
        head++;
        for (k = 0; k < 3; k++) {
          int a = mesh->tri[3 * t + k];
          int b = mesh->tri[3 * t + (k + 1) % 3];
          int other;
          mccode_mesh_edge* edge = mccode_mesh_edge_get (&edges, a, b);
          if (edge->n != 2)
            continue;
          if (edge->t0 == t) {
            other = edge->t1;
          } else {
            other = edge->t0;
          }
          if (visited[other])
            continue;
          // other uses the edge a->b in the same direction: flip it
          if (mccode_mesh_tri_has_edge (mesh, other, a, b)) {
            mccode_mesh_flip_triangle (mesh, other);
          }
          visited[other] = 1;
          queue[tail] = other;
          tail++;
        }
      }
    }
    free (edges.e);
    mccode_mesh_etab_build (&edges, mesh->tri, mesh->ntris);
    mesh->nedges = edges.n;
    mesh->oriented = 1;
    for (i = 0; i < edges.cap; i++) {
      mccode_mesh_edge* edge = &edges.e[i];
      if (!edge->n)
        continue;
      if (edge->n == 1) {
        mesh->nboundary++;
      } else if (edge->n > 2) {
        mesh->nnonmanifold++;
      } else if (edge->dir != 0) {
        mesh->oriented = 0;
      }
      // folded: the two triangles of the edge turn back onto each other, i.e.
      // their normals are antiparallel once oriented alike (dir 0)
      if (edge->n == 2) {
        double turn = coords_sp (mesh->tri_normal[edge->t0], mesh->tri_normal[edge->t1]);
        if (edge->dir != 0)
          turn = -turn;
        if (turn < -1 + MCCODE_MESH_EPSILON) {
          if (!mesh->nfolded) {
            mesh->folded_face[0] = mesh->tri_face[edge->t0];
            mesh->folded_face[1] = mesh->tri_face[edge->t1];
          }
          mesh->nfolded++;
        }
      }
    }
    if (mesh->nnonmanifold)
      mesh->oriented = 0;
    free (edges.e);
    for (i = 0; i < 3 * mesh->ntris; i++) {
      if (!used[mesh->tri[i]]) {
        used[mesh->tri[i]] = 1;
        nused++;
      }
    }
    mesh->euler = (int)(nused - mesh->nedges + mesh->ntris);
    mesh->closed = (mesh->nboundary == 0 && mesh->nnonmanifold == 0 && mesh->nfolded == 0);
    free (queue);
    free (visited);
    free (used);
  }

  // volume (divergence theorem); outward normals for closed oriented meshes
  {
    double volume = 0;
    int has_inside = (mesh->closed && mesh->oriented);
    for (i = 0; i < mesh->ntris; i++) {
      Coords a = mesh->vtx[mesh->tri[3 * i]];
      Coords b = mesh->vtx[mesh->tri[3 * i + 1]];
      Coords c = mesh->vtx[mesh->tri[3 * i + 2]];
      volume += coords_sp (a, coords_xp (b, c)) / 6;
    }
    if (has_inside && volume < 0) {
      for (i = 0; i < mesh->ntris; i++) {
        mccode_mesh_flip_triangle (mesh, i);
      }
      volume = -volume;
      mesh->flipped = 1;
    }
    if (has_inside) {
      mesh->volume = volume;
    }
  }

  // bounding sphere (Ritter)
  {
    double distance;
    double radius;
    Coords b = mccode_mesh_farthest_vertex (mesh, mesh->vtx[0], &distance);
    Coords c = mccode_mesh_farthest_vertex (mesh, b, &distance);
    mesh->bscenter = coords_scale (coords_add (b, c), 0.5);
    radius = distance / 2;
    for (i = 0; i < mesh->nverts; i++) {
      double d = coords_len (coords_sub (mesh->vtx[i], mesh->bscenter));
      if (d > radius) {
        double new_radius = (radius + d) / 2;
        Coords shift = coords_scale (coords_sub (mesh->vtx[i], mesh->bscenter), (new_radius - radius) / d);
        mesh->bscenter = coords_add (mesh->bscenter, shift);
        radius = new_radius;
      }
    }
    mesh->bsradius = radius;
  }

  mccode_mesh_build_bvh (mesh);
  mesh->ntris3 = 3 * mesh->ntris;

  MPI_MASTER (mccode_mesh_print_info (mesh););
  return mesh->ntris;
} // mccode_mesh_load

// read an STL/OFF/PLY file into mesh, see mccode-mesh-lib.h
int
mccode_mesh_init (char* filename, double scale, int face_props, mccode_mesh_struct* mesh) {
  return mccode_mesh_load (filename, scale, 0, 0, 0, 0, face_props, mesh);
}

// read a file and resize it to a bounding box, see mccode-mesh-lib.h
int
mccode_mesh_init_fit (char* filename, double xwidth, double yheight, double zdepth, int center, int face_props, mccode_mesh_struct* mesh) {
  return mccode_mesh_load (filename, 1, xwidth, yheight, zdepth, center, face_props, mesh);
}

  // ==========================================================================
  // Ray tracing
  // ==========================================================================

  // slab test of the line origin + t*direction against the box [lower, upper],
  // for t in [t_start, t_end]. Returns 1 when that part of the line meets the box.
  // The BVH traversal uses it to skip every node whose box the line misses.
  #pragma acc routine seq
static int
mccode_mesh_slab (Coords lower, Coords upper, Coords origin, Coords direction, double t_start, double t_end) {
  double origin_xyz[3] = { origin.x, origin.y, origin.z };
  double direction_xyz[3] = { direction.x, direction.y, direction.z };
  double lower_xyz[3] = { lower.x, lower.y, lower.z };
  double upper_xyz[3] = { upper.x, upper.y, upper.z };
  int k;
  for (k = 0; k < 3; k++) {
    double o = origin_xyz[k];
    double d = direction_xyz[k];
    double low = lower_xyz[k];
    double high = upper_xyz[k];
    double pad = 1e-9 * (high - low) + 1e-12 * (fabs (low) + fabs (high)) + 1e-300;
    low -= pad;
    high += pad;
    if (d == 0) {
      if (o < low || o > high)
        return 0;
    } else {
      double t1 = (low - o) / d;
      double t2 = (high - o) / d;
      if (t1 > t2) {
        double swap = t1;
        t1 = t2;
        t2 = swap;
      }
      if (t1 > t_start)
        t_start = t1;
      if (t2 < t_end)
        t_end = t2;
      if (t_start > t_end)
        return 0;
    }
  }
  return 1;
}

  // Moeller-Trumbore intersection of the line origin + t*direction with a
  // triangle of mesh, with tolerant barycentric coordinates. Returns 1 on a
  // hit, with its t in *hit_t and *on_edge = 1 when it is close to an edge.
  #pragma acc routine seq
static int
mccode_mesh_tri_hit (mccode_mesh_struct* mesh, int triangle, Coords origin, Coords direction, double* hit_t, int* on_edge) {
  Coords v0 = mesh->vtx[mesh->tri[3 * triangle]];
  Coords v1 = mesh->vtx[mesh->tri[3 * triangle + 1]];
  Coords v2 = mesh->vtx[mesh->tri[3 * triangle + 2]];
  Coords e1 = coords_sub (v1, v0);
  Coords e2 = coords_sub (v2, v0);
  Coords p = coords_xp (direction, e2);
  Coords s;
  Coords q;
  double det = coords_sp (e1, p);
  double inv;
  double u;
  double v;
  double eps = MCCODE_MESH_EPSILON;
  // parallel
  if (fabs (det) <= 1e-12 * coords_len (e1) * coords_len (e2) * coords_len (direction))
    return 0;
  inv = 1 / det;
  s = coords_sub (origin, v0);
  u = coords_sp (s, p) * inv;
  if (u < -eps || u > 1 + eps)
    return 0;
  q = coords_xp (s, e1);
  v = coords_sp (direction, q) * inv;
  if (v < -eps || u + v > 1 + eps)
    return 0;
  *hit_t = coords_sp (e2, q) * inv;
  *on_edge = (u < eps || v < eps);
  if (u + v > 1 - eps) {
    *on_edge = 1;
  }
  return 1;
}

  // BVH traversal for the line origin + t*direction, t > t_min. Stores the
  // max_hits nearest hits in hits, sorted by t, with hits on shared edges and
  // vertices kept once; every hit is visited, so a return value above
  // *stored_count means hits were dropped. When hits is NULL the hits are only counted, each
  // triangle hit once, with *ambiguous = 1 when a hit is on an edge or at the
  // origin. Returns the number of hits found.
  #pragma acc routine seq
static int
mccode_mesh_trace (mccode_mesh_struct* mesh, Coords origin, Coords direction, double t_min, mccode_mesh_hit* hits, int max_hits, int* stored_count, int* ambiguous) {
  int count_only = (hits == NULL);
  int stack[MCCODE_MESH_BVH_STACK + 2];
  int top = 0;
  int total = 0;
  double direction_length = coords_len (direction);
  double t_tolerance;
  if (direction_length <= 0)
    return 0;
  if (!mesh->nnodes)
    return 0;
  t_tolerance = 1e-9 * mesh->length_scale / direction_length;
  stack[top] = 0;
  top++;
  while (top > 0) {
    mccode_mesh_node* node;
    int t;
    top--;
    node = &mesh->node[stack[top]];
    if (!mccode_mesh_slab (node->lo, node->hi, origin, direction, t_min, FLT_MAX))
      continue;
    if (node->count == 0) {
      // cannot happen: depth limited at build
      if (top + 2 > MCCODE_MESH_BVH_STACK)
        continue;
      stack[top] = node->first;
      top++;
      stack[top] = node->first + 1;
      top++;
      continue;
    }
    for (t = node->first; t < node->first + node->count; t++) {
      double hit_t;
      int on_edge;
      int in_out;
      int k;
      int position;
      int duplicate = 0;
      mccode_mesh_hit hit;
      if (!mccode_mesh_tri_hit (mesh, t, origin, direction, &hit_t, &on_edge))
        continue;
      if (hit_t <= t_min)
        continue;
      if (coords_sp (mesh->tri_normal[t], direction) < 0) {
        in_out = 1;
      } else {
        in_out = -1;
      }
      if (count_only) {
        total++;
        if (on_edge || fabs (hit_t) <= t_tolerance)
          *ambiguous = 1;
        continue;
      }
      hit.time = hit_t;
      hit.normal = mesh->tri_normal[t];
      hit.tri = t;
      hit.face = mesh->tri_face[t];
      hit.in_out = in_out;
      hit.edge = on_edge;
      // hits on shared edges/vertices: keep once
      for (k = 0; k < *stored_count; k++) {
        if (hits[k].in_out == in_out && fabs (hits[k].time - hit_t) <= t_tolerance) {
          duplicate = 1;
          break;
        }
      }
      if (duplicate)
        continue;
      total++;
      position = *stored_count;
      if (position == max_hits) {
        if (max_hits == 0)
          continue;
        if (hit_t >= hits[max_hits - 1].time)
          continue;
        position = max_hits - 1;
      } else {
        (*stored_count)++;
      }
      while (position > 0 && hits[position - 1].time > hit_t) {
        hits[position] = hits[position - 1];
        position--;
      }
      hits[position] = hit;
    }
  }
  return total;
}

// set once a hit buffer overflow has been reported
int mccode_mesh_overflow_warned = 0;
  #pragma acc declare create(mccode_mesh_overflow_warned)

  // intersections of a line with mesh, see mccode-mesh-lib.h
  #pragma acc routine seq
int
mccode_mesh_intersect (mccode_mesh_struct* mesh, Coords position, Coords direction, double t_min, mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS]) {
  int stored = 0;
  int ambiguous = 0;
  int total = mccode_mesh_trace (mesh, position, direction, t_min, hits, MCCODE_MESH_MAX_HITS, &stored, &ambiguous);
  if (total > stored && !mccode_mesh_overflow_warned) {
    mccode_mesh_overflow_warned = 1;
    fprintf (stderr,
             "Warning: %s: a ray crossed the mesh %d times, but only the %d nearest hits are kept "
             "(mccode-mesh-lib).\n"
             "  To keep more, add this line after the DEFINE INSTRUMENT line of your .instr file:\n"
             "    DEPENDENCY \" -DMCCODE_MESH_MAX_HITS=%d \"\n"
             "  This warning is shown once.\n",
             mesh->filename, total, MCCODE_MESH_MAX_HITS, total);
  }
  return stored;
}

  // ==========================================================================
  // Ray tracing of parabolas (e.g. under gravity)
  // ==========================================================================

  // real roots of quadratic*t^2 + linear*t + constant_term = 0 in roots[0..1],
  // sorted, solving the linear equation when quadratic is 0. Returns their number.
  #pragma acc routine seq
static int
mccode_mesh_quadratic_roots (double quadratic, double linear, double constant_term, double roots[2]) {
  double discriminant;
  double q;
  if (quadratic == 0) {
    if (linear == 0)
      return 0;
    roots[0] = -constant_term / linear;
    return 1;
  }
  discriminant = linear * linear - 4 * quadratic * constant_term;
  if (discriminant < 0)
    return 0;
  // q avoids the cancellation of -linear + sqrt(discriminant)
  q = -0.5 * (linear + copysign (sqrt (discriminant), linear));
  if (q == 0) {
    roots[0] = 0;
    return 1;
  }
  roots[0] = q / quadratic;
  roots[1] = constant_term / q;
  if (roots[0] > roots[1]) {
    double swap = roots[0];
    roots[0] = roots[1];
    roots[1] = swap;
  }
  return 2;
}

  // box test of the parabola origin + t*velocity + t^2/2*acceleration, for t in
  // [t_start, t_end]. Each axis cuts the time range into pieces at the times
  // the coordinate equals a box border; the range is narrowed to the hull of the
  // pieces within the box. Returns 0 only when the parabola misses the box; it
  // may return 1 for a box it misses, which only costs extra triangle tests.
  #pragma acc routine seq
static int
mccode_mesh_slab_gravity (Coords lower, Coords upper, Coords origin, Coords velocity, Coords acceleration, double t_start, double t_end) {
  double origin_xyz[3] = { origin.x, origin.y, origin.z };
  double velocity_xyz[3] = { velocity.x, velocity.y, velocity.z };
  double acceleration_xyz[3] = { acceleration.x, acceleration.y, acceleration.z };
  double lower_xyz[3] = { lower.x, lower.y, lower.z };
  double upper_xyz[3] = { upper.x, upper.y, upper.z };
  int axis;
  for (axis = 0; axis < 3; axis++) {
    double low = lower_xyz[axis];
    double high = upper_xyz[axis];
    double pad = 1e-9 * (high - low) + 1e-12 * (fabs (low) + fabs (high)) + 1e-300;
    double half_a = 0.5 * acceleration_xyz[axis];
    double v = velocity_xyz[axis];
    double o = origin_xyz[axis];
    double borders[2];
    double cuts[6];
    double roots[2];
    double inside_start = FLT_MAX;
    double inside_end = -FLT_MAX;
    int ncuts = 0;
    int i_border;
    int i_cut;
    borders[0] = low - pad;
    borders[1] = high + pad;
    cuts[ncuts] = t_start;
    ncuts++;
    for (i_border = 0; i_border < 2; i_border++) {
      int nroots = mccode_mesh_quadratic_roots (half_a, v, o - borders[i_border], roots);
      int i_root;
      for (i_root = 0; i_root < nroots; i_root++) {
        if (roots[i_root] > t_start && roots[i_root] < t_end) {
          cuts[ncuts] = roots[i_root];
          ncuts++;
        }
      }
    }
    cuts[ncuts] = t_end;
    ncuts++;
    // insertion sort of the few cut times
    for (i_cut = 1; i_cut < ncuts; i_cut++) {
      double cut = cuts[i_cut];
      int position = i_cut;
      while (position > 0 && cuts[position - 1] > cut) {
        cuts[position] = cuts[position - 1];
        position--;
      }
      cuts[position] = cut;
    }
    // the coordinate stays on one side of each border within a piece, so its
    // value in the middle tells whether the whole piece is within the box.
    // That value is compared with a rounding margin, as a piece may be only a
    // few ulp long, e.g. for a flat box.
    for (i_cut = 0; i_cut + 1 < ncuts; i_cut++) {
      double middle = 0.5 * cuts[i_cut] + 0.5 * cuts[i_cut + 1];
      double coordinate = o + (v + half_a * middle) * middle;
      double margin = 1e-12 * (fabs (o) + fabs (v * middle) + fabs (half_a * middle * middle));
      if (coordinate >= borders[0] - margin && coordinate <= borders[1] + margin) {
        if (cuts[i_cut] < inside_start)
          inside_start = cuts[i_cut];
        if (cuts[i_cut + 1] > inside_end)
          inside_end = cuts[i_cut + 1];
      }
    }
    if (inside_start > inside_end)
      return 0;
    t_start = inside_start;
    t_end = inside_end;
  }
  return 1;
}

  // intersections of the parabola origin + t*velocity + t^2/2*acceleration with
  // a triangle of mesh: the times it crosses the plane of the triangle, kept
  // when the crossing point is within the triangle (same tolerance as
  // mccode_mesh_tri_hit). Returns their number (0 to 2), with the times in hit_t and
  // on_edge = 1 for a crossing close to an edge.
  #pragma acc routine seq
static int
mccode_mesh_tri_hit_gravity (mccode_mesh_struct* mesh, int triangle, Coords origin, Coords velocity, Coords acceleration, double hit_t[2], int on_edge[2]) {
  Coords v0 = mesh->vtx[mesh->tri[3 * triangle]];
  Coords e1 = coords_sub (mesh->vtx[mesh->tri[3 * triangle + 1]], v0);
  Coords e2 = coords_sub (mesh->vtx[mesh->tri[3 * triangle + 2]], v0);
  Coords normal = mesh->tri_normal[triangle];
  double e1_e1 = coords_sp (e1, e1);
  double e1_e2 = coords_sp (e1, e2);
  double e2_e2 = coords_sp (e2, e2);
  double denominator = e1_e1 * e2_e2 - e1_e2 * e1_e2;
  double eps = MCCODE_MESH_EPSILON;
  double roots[2];
  int nroots;
  int i_root;
  int nhits = 0;
  if (denominator <= 0)
    return 0;
  nroots = mccode_mesh_quadratic_roots (0.5 * coords_sp (normal, acceleration), coords_sp (normal, velocity), coords_sp (normal, coords_sub (origin, v0)), roots);
  for (i_root = 0; i_root < nroots; i_root++) {
    double time = roots[i_root];
    Coords point = coords_add (origin, coords_add (coords_scale (velocity, time), coords_scale (acceleration, 0.5 * time * time)));
    Coords relative = coords_sub (point, v0);
    double r_e1 = coords_sp (relative, e1);
    double r_e2 = coords_sp (relative, e2);
    // barycentric coordinates along e1 (u) and e2 (v), as in mccode_mesh_tri_hit
    double u = (e2_e2 * r_e1 - e1_e2 * r_e2) / denominator;
    double v = (e1_e1 * r_e2 - e1_e2 * r_e1) / denominator;
    if (u < -eps || u > 1 + eps || v < -eps || u + v > 1 + eps)
      continue;
    hit_t[nhits] = time;
    on_edge[nhits] = (u < eps || v < eps || u + v > 1 - eps);
    nhits++;
  }
  return nhits;
}

  // BVH traversal for the parabola origin + t*velocity + t^2/2*acceleration,
  // t > t_min. Stores the max_hits nearest hits in hits, sorted by t, with hits
  // on shared edges and vertices kept once, as mccode_mesh_trace does for a line.
  // Returns the number of hits found; above *stored_count, hits were dropped.
  #pragma acc routine seq
static int
mccode_mesh_trace_gravity (mccode_mesh_struct* mesh, Coords origin, Coords velocity, Coords acceleration, double t_min, mccode_mesh_hit* hits, int max_hits, int* stored_count) {
  int stack[MCCODE_MESH_BVH_STACK + 2];
  int top = 0;
  int total = 0;
  // a parabola may start at rest: its speed over the mesh size is then about
  // sqrt(|acceleration| * size)
  double speed = coords_len (velocity) + sqrt (coords_len (acceleration) * mesh->length_scale);
  double t_tolerance;
  if (speed <= 0)
    return 0;
  if (!mesh->nnodes)
    return 0;
  t_tolerance = 1e-9 * mesh->length_scale / speed;
  stack[top] = 0;
  top++;
  while (top > 0) {
    mccode_mesh_node* node;
    int triangle;
    top--;
    node = &mesh->node[stack[top]];
    if (!mccode_mesh_slab_gravity (node->lo, node->hi, origin, velocity, acceleration, t_min, FLT_MAX))
      continue;
    if (node->count == 0) {
      // cannot happen: depth limited at build
      if (top + 2 > MCCODE_MESH_BVH_STACK)
        continue;
      stack[top] = node->first;
      top++;
      stack[top] = node->first + 1;
      top++;
      continue;
    }
    for (triangle = node->first; triangle < node->first + node->count; triangle++) {
      double crossing_t[2];
      int crossing_edge[2];
      int ncrossings = mccode_mesh_tri_hit_gravity (mesh, triangle, origin, velocity, acceleration, crossing_t, crossing_edge);
      int i_crossing;
      for (i_crossing = 0; i_crossing < ncrossings; i_crossing++) {
        double hit_t = crossing_t[i_crossing];
        Coords hit_velocity = coords_add (velocity, coords_scale (acceleration, hit_t));
        int in_out;
        int k;
        int position;
        int duplicate = 0;
        mccode_mesh_hit hit;
        if (hit_t <= t_min)
          continue;
        if (coords_sp (mesh->tri_normal[triangle], hit_velocity) < 0) {
          in_out = 1;
        } else {
          in_out = -1;
        }
        hit.time = hit_t;
        hit.normal = mesh->tri_normal[triangle];
        hit.tri = triangle;
        hit.face = mesh->tri_face[triangle];
        hit.in_out = in_out;
        hit.edge = crossing_edge[i_crossing];
        // hits on shared edges/vertices: keep once
        for (k = 0; k < *stored_count; k++) {
          if (hits[k].in_out == in_out && fabs (hits[k].time - hit_t) <= t_tolerance) {
            duplicate = 1;
            break;
          }
        }
        if (duplicate)
          continue;
        total++;
        position = *stored_count;
        if (position == max_hits) {
          if (hit_t >= hits[max_hits - 1].time)
            continue;
          position = max_hits - 1;
        } else {
          (*stored_count)++;
        }
        while (position > 0 && hits[position - 1].time > hit_t) {
          hits[position] = hits[position - 1];
          position--;
        }
        hits[position] = hit;
      }
    }
  }
  return total;
}

  // intersections of a parabola with mesh, see mccode-mesh-lib.h
  #pragma acc routine seq
int
mccode_mesh_intersect_gravity (mccode_mesh_struct* mesh, Coords position, Coords velocity, Coords acceleration, double t_min, mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS]) {
  int stored = 0;
  int total;
  // no acceleration: the faster straight-line tracing
  if (acceleration.x == 0 && acceleration.y == 0 && acceleration.z == 0)
    return mccode_mesh_intersect (mesh, position, velocity, t_min, hits);
  total = mccode_mesh_trace_gravity (mesh, position, velocity, acceleration, t_min, hits, MCCODE_MESH_MAX_HITS, &stored);
  if (total > stored && !mccode_mesh_overflow_warned) {
    mccode_mesh_overflow_warned = 1;
    fprintf (stderr,
             "Warning: %s: a parabola crossed the mesh %d times, but only the %d nearest hits are kept "
             "(mccode-mesh-lib).\n"
             "  To keep more, add this line after the DEFINE INSTRUMENT line of your .instr file:\n"
             "    DEPENDENCY \" -DMCCODE_MESH_MAX_HITS=%d \"\n"
             "  This warning is shown once.\n",
             mesh->filename, total, MCCODE_MESH_MAX_HITS, total);
  }
  return stored;
}

  // 1 when point is inside the box [lower, upper], borders included
  #pragma acc routine seq
static int
mccode_mesh_in_box (Coords point, Coords lower, Coords upper) {
  if (point.x < lower.x || point.x > upper.x)
    return 0;
  if (point.y < lower.y || point.y > upper.y)
    return 0;
  if (point.z < lower.z || point.z > upper.z)
    return 0;
  return 1;
}

  // point in (closed) mesh test, see mccode-mesh-lib.h
  #pragma acc routine seq
int
mccode_mesh_inside (mccode_mesh_struct* mesh, Coords position) {
  // fixed, "irrational" directions: no random numbers are consumed
  const double D[3][3] = { { 0.4719, 0.6213, 0.6254 }, { 0.8017, -0.3259, 0.5012 }, { -0.2263, 0.9147, -0.3349 } };
  int j;
  int votes = 0;
  if (!mccode_mesh_in_box (position, mesh->bbmin, mesh->bbmax))
    return 0;
  for (j = 0; j < 3; j++) {
    int stored = 0;
    int ambiguous = 0;
    Coords direction = coords_set (D[j][0], D[j][1], D[j][2]);
    int n = mccode_mesh_trace (mesh, position, direction, 0, NULL, 0, &stored, &ambiguous);
    if (!ambiguous)
      return (int)(n % 2);
    votes += (int)(n % 2);
  }
  return votes >= 2;
}

  // first entry and exit of a line through mesh, see mccode-mesh-lib.h
  #pragma acc routine seq
int
mccode_mesh_entry_exit (mccode_mesh_struct* mesh, Coords position, Coords velocity, double* t_in, double* t_out, mccode_mesh_hit* first) {
  mccode_mesh_hit hits[MCCODE_MESH_MAX_HITS];
  int nhits = mccode_mesh_intersect (mesh, position, velocity, 0, hits);
  int inside = 0;
  if (!nhits)
    return 0;
  // normals of a closed, oriented mesh point outward: leaving first means inside
  if (mesh->closed && mesh->oriented)
    inside = hits[0].in_out < 0;
  else if (mesh->closed)
    inside = mccode_mesh_inside (mesh, position);
  if (first)
    *first = hits[0];
  if (inside) {
    *t_in = 0;
    *t_out = hits[0].time + 1e-13;
    return 1;
  }
  *t_in = hits[0].time + 1e-13;
  *t_out = (nhits > 1 ? hits[1].time : hits[0].time) + 1e-13;
  return 2;
}

  // closed check, see mccode-mesh-lib.h
int
mccode_mesh_check_closed (mccode_mesh_struct* mesh) {
  if (mesh->nboundary || mesh->nnonmanifold) {
    fprintf (stderr, "Error: %s: %d boundary and %d non-manifold edges: the mesh is not closed (mccode-mesh-lib)\n", mesh->filename, mesh->nboundary,
             mesh->nnonmanifold);
    return 0;
  }
  if (mesh->nfolded) {
    fprintf (stderr,
             "Error: %s: %d edges where the surface folds back onto itself, e.g. between faces %d and %d (0-based): "
             "the mesh overlaps itself, so inside and outside are not defined (mccode-mesh-lib)\n",
             mesh->filename, mesh->nfolded, mesh->folded_face[0], mesh->folded_face[1]);
    return 0;
  }
  return 1;
}

  // per-face property, see mccode-mesh-lib.h
  #pragma acc routine seq
double
mccode_mesh_face_prop (mccode_mesh_struct* mesh, int face, int property, double fallback) {
  if (!mesh || !mesh->facePropArray)
    return fallback;
  if (property < 0 || property >= mesh->nfaceprops)
    return fallback;
  if (face < 0 || face >= mesh->nfaces)
    return fallback;
  return mesh->facePropArray[(int)property * mesh->nfaces + face];
}

// ==========================================================================
// Info, display, free
// ==========================================================================

// print a summary of mesh (sizes, topology, volume)
void
mccode_mesh_print_info (mccode_mesh_struct* mesh) {
  printf ("  %s: %d vertices (%d duplicates welded), %d faces, %d triangles", mesh->filename, mesh->nverts, mesh->nwelded, mesh->nfaces, mesh->ntris);
  if (mesh->nduplicate)
    printf (" (%d duplicated faces removed)", mesh->nduplicate);
  if (mesh->ndegenerate)
    printf (" (%d degenerate dropped)", mesh->ndegenerate);
  printf ("\n  Bounding box [%g:%g]x[%g:%g]x[%g:%g], area %g", mesh->bbmin.x, mesh->bbmax.x, mesh->bbmin.y, mesh->bbmax.y, mesh->bbmin.z, mesh->bbmax.z,
          mesh->area);
  if (mesh->volume)
    printf (", volume %g", mesh->volume);
  printf ("\n  Topology: %d edges, Euler characteristic %d, %s, %s%s\n", mesh->nedges, mesh->euler, mesh->closed ? "closed" : "OPEN",
          mesh->oriented ? "consistently oriented" : "NOT consistently oriented", mesh->flipped ? " (orientation reversed to outward normals)" : "");
  if (mesh->nboundary || mesh->nnonmanifold) {
    printf ("  Warning: %d boundary and %d non-manifold edges: the mesh does not enclose a volume.\n", mesh->nboundary, mesh->nnonmanifold);
  }
  if (mesh->nfolded) {
    printf ("  Warning: %d edges where the surface folds back onto itself, e.g. between faces %d and %d (0-based).\n", mesh->nfolded, mesh->folded_face[0],
            mesh->folded_face[1]);
  }

  if (mesh->nfaceprops)
    printf ("  Per-face properties: %d\n", mesh->nfaceprops);
}

// append printf-style text to the string *buffer of *capacity bytes that
// holds *length characters, growing the buffer as needed
static void
mccode_mesh_append (char** buffer, size_t* capacity, size_t* length, const char* format, ...) {
  va_list arguments;
  int written;
  va_start (arguments, format);
  written = vsnprintf (*buffer + *length, *capacity - *length, format, arguments);
  va_end (arguments);
  if (written < 0)
    return;
  if (*length + written + 1 > *capacity) {
    while (*length + written + 1 > *capacity) {
      *capacity *= 2;
    }
    *buffer = mccode_mesh_xrealloc (*buffer, *capacity);
    va_start (arguments, format);
    vsnprintf (*buffer + *length, *capacity - *length, format, arguments);
    va_end (arguments);
  }
  *length += written;
}

// draw the polygon edges of mesh (each once), or a polyhedron with mcdotrace==2
void
mccode_mesh_display (mccode_mesh_struct* mesh) {
  int i, j;
  if (!mesh || !mesh->faceSize)
    return;
  if (mcdotrace == 2) {
    // polyhedron as JSON, polygons as in the file
    size_t capacity = 4096;
    size_t length = 0;
    char* json = mccode_mesh_xrealloc (NULL, capacity);
    json[0] = 0;
    mccode_mesh_append (&json, &capacity, &length, "{ \"vertices\": [");
    for (i = 0; i < mesh->nverts; i++) {
      const char* separator = ", ";
      if (i == mesh->nverts - 1)
        separator = "";
      mccode_mesh_append (&json, &capacity, &length, "[%g, %g, %g]%s", mesh->vtx[i].x, mesh->vtx[i].y, mesh->vtx[i].z, separator);
    }
    mccode_mesh_append (&json, &capacity, &length, "], \"faces\": [");
    i = 0;
    while (i < mesh->faceSize) {
      int n = mesh->faceArray[i];
      mccode_mesh_append (&json, &capacity, &length, "{ \"face\": [");
      for (j = 1; j <= n; j++) {
        const char* separator = ", ";
        if (j == n)
          separator = "";
        mccode_mesh_append (&json, &capacity, &length, "%d%s", mesh->faceArray[i + j], separator);
      }
      mccode_mesh_append (&json, &capacity, &length, "]}");
      i += n + 1;
      if (i < mesh->faceSize)
        mccode_mesh_append (&json, &capacity, &length, ", ");
    }
    mccode_mesh_append (&json, &capacity, &length, "]}");
    mcdis_polyhedron (json);
    free (json);
  } else {
    // each polygon edge once, a random subset when there are too many
    mccode_mesh_etab edges;
    int ncorners = 0;
    double ratio = MCCODE_MESH_DISPLAY_MAX;
    for (i = 0; i < mesh->faceSize; i += mesh->faceArray[i] + 1) {
      ncorners += mesh->faceArray[i];
    }
    mccode_mesh_etab_alloc (&edges, ncorners);
    if (ncorners > 0)
      ratio = (double)MCCODE_MESH_DISPLAY_MAX / (double)ncorners;
    for (i = 0; i < mesh->faceSize; i += mesh->faceArray[i] + 1) {
      int n = mesh->faceArray[i];
      for (j = 0; j < n; j++) {
        int a = mesh->faceArray[i + 1 + j];
        int b = mesh->faceArray[i + 1 + (j + 1) % n];
        mccode_mesh_edge* edge;
        if (a == b)
          continue;
        edge = mccode_mesh_edge_get (&edges, a, b);
        edge->n++;
        if (edge->n > 1)
          continue;
        if (ratio < 1 && rand01 () > ratio)
          continue;
        mcdis_line (mesh->vtx[a].x, mesh->vtx[a].y, mesh->vtx[a].z, mesh->vtx[b].x, mesh->vtx[b].y, mesh->vtx[b].z);
      }
    }
    free (edges.e);
  }
}

// release the memory held by mesh
void
mccode_mesh_free (mccode_mesh_struct* mesh) {
  if (!mesh)
    return;
  free (mesh->vtx);
  free (mesh->tri);
  free (mesh->tri_face);
  free (mesh->tri_normal);
  free (mesh->node);
  free (mesh->faceArray);
  free (mesh->facePropArray);
  memset (mesh, 0, sizeof (mccode_mesh_struct));
}

  #ifdef OPENACC // Restore fprintf for code following this lib
    #undef fprintf
  #endif

#endif // MCCODE_MESH_LIB_C

// end of mccode-mesh-lib.c
#line 316 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"


  /* Declare structures and functions only once in each instrument. */
  #ifndef SINGLE_CRYSTAL_DECL
  #define SINGLE_CRYSTAL_DECL

  #ifndef Mosaic_AB_Undefined
  #define Mosaic_AB_Undefined {0,0, 0,0,0, 0,0,0}
  #endif

  #ifndef MCSX_REFL_SLIST_SIZE
  #define MCSX_REFL_SLIST_SIZE 128
  #endif

  struct hkl_data {
    int h, k, l;                /* Indices for this reflection */
    double F2;                  /* Value of structure factor */
    double tau_x, tau_y, tau_z; /* Coordinates in reciprocal space */
    double tau;                 /* Length of (tau_x, tau_y, tau_z) */
    double u1x, u1y, u1z;       /* First axis of local coordinate system */
    double u2x, u2y, u2z;       /* Second axis of local coordinate system */
    double u3x, u3y, u3z;       /* Third axis of local coordinate system */
    double sig123;              /* The product sig1*sig2*sig3 = volume of spot */
    double m1, m2, m3;          /* Diagonal matrix representation of Gauss */
    double cutoff;              /* Cutoff value for Gaussian tails */
  };

  struct tau_data {
    int index; /* Index into reflection table */
    double refl;
    double xsect;
    /* The following vectors are in local koordinates. */
    double rho_x, rho_y, rho_z; /* The vector ki - tau */
    double rho;                 /* Length of rho vector */
    double ox, oy, oz;          /* Origin of Ewald sphere tangent plane */
    double b1x, b1y, b1z;       /* Spanning vectors of Ewald sphere tangent */
    double b2x, b2y, b2z;
    double l11, l12, l22; /* Cholesky decomposition L of 2D Gauss */
    double y0x, y0y;      /* 2D Gauss center in tangent plane */
  };

  struct hkl_info_struct {
    int count;                  /* Number of reflections */
    double m_delta_d_d;         /* Delta-d/d FWHM */
    double m_ax, m_ay, m_az;    /* First unit cell axis (direct space, AA) */
    double m_bx, m_by, m_bz;    /* Second unit cell axis */
    double m_cx, m_cy, m_cz;    /* Third unit cell axis */
    double asx, asy, asz;       /* First reciprocal lattice axis (1/AA) */
    double bsx, bsy, bsz;       /* Second reciprocal lattice axis */
    double csx, csy, csz;       /* Third reciprocal lattice axis */
    double m_a, m_b, m_c;       /* length of lattice parameter lengths */
    double m_aa, m_bb, m_cc;    /* lattice angles */
    double sigma_a, sigma_i;    /* abs and inc X sect */
    double rho;                 /* density */
    double at_weight;           /* atomic weight */
    double at_nb;               /* nb of atoms in a cell */
    double V0;                  /* Unit cell volume (AA**3) */
    int column_order[5];        /* column signification [h,k,l,F,F2] */
    int recip;                  /* Flag to indicate if recip or direct cell axes given */
    int shape;                  /* 0:cylinder, 1:box, 2:sphere 3:any shape*/
    int flag_warning;           /* number of warnings */
    int flag_barns;             /* 1: F2 in barns, 0: in fm^2 */
    char type;                  /* type of last event: t=transmit,c=coherent or i=incoherent */
    int h, k, l;                /* last coherent scattering momentum transfer indices */
    int tau_count;              /* Number of reflections within cutoff */
    double coh_refl, coh_xsect; /* cross section computed with last tau_list */
    double kix, kiy, kiz;       /* last incoming neutron ki */
    int nb_reuses, nb_refl, nb_refl_count;
    int max_tau_count;
  };
  #pragma acc routine
  int
  SX_list_compare (void const* a, void const* b) {
    struct hkl_data const* pa = a;
    struct hkl_data const* pb = b;

    /* Sort by tau */
    if (pa->tau < pb->tau)
      return -1;
    if (pa->tau > pb->tau)
      return 1;

    /* Sort by tau_x */
    if (pa->tau_x < pb->tau_x)
      return -1;
    if (pa->tau_x > pb->tau_x)
      return 1;

    /* Sort by tau_y */
    if (pa->tau_y < pb->tau_y)
      return -1;
    if (pa->tau_y > pb->tau_y)
      return 1;

    /* Sort by tau_z */
    if (pa->tau_z < pb->tau_z)
      return -1;
    if (pa->tau_z > pb->tau_z)
      return 1;

    /* In case of tie, sort by F2 also */
    if (pa->F2 < pb->F2)
      return -1;
    if (pa->F2 > pb->F2)
      return 1;

    return 0;
  } /* SX_list_compare */

  #ifndef CIF2HKL
  #define CIF2HKL
  // hkl_filename = cif2hkl(file, options)
  //   used to convert CIF/CFL/INS file into F2(hkl)
  //   the CIF2HKL env var can point to a cif2hkl executable
  //   else the McCode binary is attempted, then the system.
  char*
  cif2hkl (char* infile, char* options) {
    char cmd[1024];
    int ret = 0;
    int found = 0;
    char* OUTFILE;
    char* inpath;

    // get filename extension
    const char* ext = strrchr (infile, '.');
    if (!ext || ext == infile)
      return infile;
    else
      ext++;

    // return input when no extension or not a CIF/FullProf/ShelX file
    if (strcasecmp (ext, "cif") && strcasecmp (ext, "pcr") && strcasecmp (ext, "cfl") && strcasecmp (ext, "shx") && strcasecmp (ext, "ins")
        && strcasecmp (ext, "res"))
      return infile;

    OUTFILE = malloc (1024);
    if (!OUTFILE) {
      free (OUTFILE);
      return infile;
    }
    inpath = malloc (1024);
    if (!inpath) {
      free (OUTFILE);
      free (inpath);
      return infile;
    }

    // get input file path from read-table:Open_File
    FILE* f_infile = Open_File (infile, "r", inpath);
    if (!f_infile) {
      free (OUTFILE);
      free (inpath);
      free (f_infile);
      return infile;
    }
    fclose (f_infile);

    strncpy (OUTFILE, tmpnam (NULL), 1024); // create an output temporary file name

    // try in order the CIF2HKL env var, then the system cif2hkl, then the McCode one
    if (!found && getenv ("CIF2HKL")) {
      snprintf (cmd, 1024, "%s -o %s %s %s", getenv ("CIF2HKL"), OUTFILE, options, inpath);
      ret = system (cmd);
      if (ret != -1 && ret != 127)
        found = 1;
    }
    if (!found) {
      // try with cif2hkl command from the system PATH
      snprintf (cmd, 1024, "%s -o %s %s %s", "cif2hkl", OUTFILE, options, inpath);
      ret = system (cmd);
      if (ret != -1 && ret != 127)
        found = 1;
    }
    if (!found) {
      // As a last resort, attempt with cif2hkl from $MCSTAS/bin
      snprintf (cmd, 1024, "%s%c%s%c%s -o %s %s %s", getenv (FLAVOR_UPPER) ? getenv (FLAVOR_UPPER) : MCSTAS, MC_PATHSEP_C, "bin", MC_PATHSEP_C, "cif2hkl",
                OUTFILE, options, inpath);
      ret = system (cmd);
    }
    // ret = -1:  child process could not be created
    // ret = 127: shell could not be executed in the child process
    if (ret == -1 || ret == 127) {
      free (OUTFILE);
      return (NULL);
    }

    // test if the result file has been created
    FILE* file = fopen (OUTFILE, "r");
    if (!file) {
      free (OUTFILE);
      return (NULL);
    }
    MPI_MASTER (printf ("%s: INFO: Converting %s into F2(HKL) list %s\n", __FILE__, infile, OUTFILE); printf ("%s\n", cmd););
    fflush (NULL);
    fclose (file);
    return (OUTFILE);
  } // cif2hkl
  #endif

  /* ------------------------------------------------------------------------ */
  /* Support for reflections given as NCrystal cfg-strings */

#line 1 "mccode-ncrystal-lib.h"
/*******************************************************************************
*
* McStas, neutron ray-tracing package
*         Copyright (C) 1997-2026, All rights reserved
*         DTU Physics, Kgs. Lyngby, Denmark
*
* Library: share/mccode-ncrystal-lib.h
*
* %Identification
* Written by: Thomas Kittelmann
* Date: 2026
* Origin: ESS
*
* Common functionality for McStas components using NCrystal (NCrystal_sample,
* NCrystal_process, Union_NCrystal_material, NCrystal_filter, PowderN,
* Single_crystal), included with %include "mccode-ncrystal-lib" in a SHARE
* section. It also includes the NCrystal C API (ncrystal.h).
*
*******************************************************************************/

#ifndef MCCODE_NCRYSTAL_LIB_H
#define MCCODE_NCRYSTAL_LIB_H

#if defined(WIN32) || defined(_WIN32)
#include "NCrystal\\ncrystal.h"
#else
#include "NCrystal/ncrystal.h"
#endif

/* Set up NCrystal's search path for data files. To be called before loading
   any NCrystal materials. Calling it more than once has no further effect.

   This adds the same directories to the NCrystal search path as searched by
   Open_File() in read_table-lib (used by most McStas components to find data
   files): the directory of the instrument file, the directory of the
   executable, and the data/ and contrib/ directories of the McStas
   installation. So data files (e.g. "localdata/X.ncmat") are found by NCrystal
   in the same way as other data files. (NCrystal itself already searches
   relative to the current working directory, like Open_File()). */
void mccode_setup_ncrystal_search_paths( void );

/* Table of the macroscopic total cross section (scattering plus absorption, in
   1/m) of an isotropic material vs. the neutron wavelength (in Aa), e.g. for
   attenuating a beam passing through the material. */
typedef struct {
  unsigned n;
  double* wl;
  double* macroxs;
} mccode_ncrystal_xstable_t;

/* Initialise the table for the material given by the NCrystal cfg-string. This
   first calls mccode_setup_ncrystal_search_paths. The table is provided by
   NCrystal (ncrystal_filtertable), or created here with versions of NCrystal
   which do not provide it (with a warning). The compname is used in
   messages. */
void mccode_init_ncrystal_xstable( mccode_ncrystal_xstable_t* table,
                                   const char* cfgstr, const char* compname );

/* Macroscopic cross section (in 1/m) at the given wavelength (in Aa). Can also
   be used on GPUs. */
#pragma acc routine seq
double mccode_eval_ncrystal_xstable( const mccode_ncrystal_xstable_t* table,
                                     double wavelength );

/* Free the memory of the table. */
void mccode_free_ncrystal_xstable( mccode_ncrystal_xstable_t* table );

#endif
#line 1 "mccode-ncrystal-lib.c"
/*******************************************************************************
*
* McStas, neutron ray-tracing package
*         Copyright (C) 1997-2026, All rights reserved
*         DTU Physics, Kgs. Lyngby, Denmark
*
* Library: share/mccode-ncrystal-lib.c
*
* %Identification
* Written by: Thomas Kittelmann
* Date: 2026
* Origin: ESS
*
* Common functionality for McStas components using NCrystal. See
* mccode-ncrystal-lib.h.
*
*******************************************************************************/

#ifndef MCCODE_NCRYSTAL_LIB_H
#include "mccode-ncrystal-lib.h"
#endif

/* Same default as in read_table-lib.h: */
#ifndef MCSTAS
#ifdef WIN32
#define MCSTAS "C:\\mcstas\\lib"
#else
#define MCSTAS "/usr/local/lib/mcstas"
#endif
#endif

/* Absolute path of dir, with "." and ".." components resolved, and without
   repeated or trailing path separators (used to detect directories added more
   than once, and for printing). Returns 0 on failure. */
static int
mccode_ncrystal_normalise_dir (const char* dir, char* out, size_t out_size) {
  char tmp[2048];
  char cwd[1024];
  const char* c = tmp;
  size_t n = 0, len;
  if (dir[0] == '/' || dir[0] == MC_PATHSEP_C || (dir[0] && dir[1] == ':')) {
    snprintf (tmp, sizeof (tmp), "%s", dir);
  } else {
    if (!getcwd (cwd, sizeof (cwd)))
      return 0;
    snprintf (tmp, sizeof (tmp), "%s%c%s", cwd, MC_PATHSEP_C, dir);
  }
  /* Keep a Windows drive letter ("C:"), then add the components one by one: */
  if (tmp[0] && tmp[1] == ':') {
    out[n++] = tmp[0];
    out[n++] = ':';
    c += 2;
  }
  while (*c) {
    while (*c == '/' || *c == MC_PATHSEP_C)
      ++c;
    for (len = 0; c[len] && c[len] != '/' && c[len] != MC_PATHSEP_C; ++len)
      ;
    if (len == 0 || (len == 1 && c[0] == '.')) {
      /* nothing to add */
    } else if (len == 2 && c[0] == '.' && c[1] == '.') {
      while (n > 0 && out[n - 1] != MC_PATHSEP_C)
        --n; /* remove the last component */
      if (n > 0 && !(n == 1 || (n == 3 && out[1] == ':')))
        --n; /* and its separator (except for the root directory) */
    } else {
      if (n + len + 2 >= out_size)
        return 0;
      if (n == 0 || out[n - 1] != MC_PATHSEP_C)
        out[n++] = MC_PATHSEP_C;
      memcpy (out + n, c, len);
      n += len;
    }
    c += len;
  }
  if (n == 0 || (n == 2 && out[1] == ':'))
    out[n++] = MC_PATHSEP_C; /* root directory */
  out[n] = '\0';
  return 1;
}

/* Add an existing directory to the NCrystal search path, unless already added: */
static void
mccode_ncrystal_add_search_dir (const char* dir, char* added, size_t added_size) {
  static char done[4][1024];
  static int ndone = 0;
  char norm[1024];
  int i;
  DIR* handle = opendir (dir);
  if (!handle)
    return;
  closedir (handle);
  if (!mccode_ncrystal_normalise_dir (dir, norm, sizeof (norm)))
    return;
  for (i = 0; i < ndone; ++i)
    if (!strcmp (done[i], norm))
      return;
  if (ndone < 4)
    strcpy (done[ndone++], norm);
  ncrystal_add_custom_search_dir (dir);
  if (strlen (added) + strlen (norm) + 3 < added_size) {
    if (added[0])
      strcat (added, ", ");
    strcat (added, norm);
  }
}

/* Add the directory part of a file path (up to and including the last path
   separator), in the same way as Open_File() does it: */
static void
mccode_ncrystal_add_dir_of (const char* file, char* added, size_t added_size) {
  char dir[1024];
  const char* path_pos;
  size_t path_length;
  if (!file || file[0] == '\0')
    return;
  path_pos = strrchr (file, MC_PATHSEP_C);
  if (!path_pos)
    return;
  path_length = path_pos + 1 - file;
  if (path_length >= sizeof (dir))
    return;
  strncpy (dir, file, path_length);
  dir[path_length] = '\0';
  mccode_ncrystal_add_search_dir (dir, added, added_size);
}

void
mccode_setup_ncrystal_search_paths (void) {
  /* NB: This must add the same directories, in the same order, as searched by
     Open_File() in read_table-lib.c. Please keep the two in sync. */
  static int done = 0;
  char dir[1024];
  char added[4096];
  const char* mcstas_dir;

  if (done)
    return;
  done = 1;
  added[0] = '\0';

  mccode_ncrystal_add_dir_of (instrument_source, added, sizeof (added));
  mccode_ncrystal_add_dir_of (instrument_exe, added, sizeof (added));

  mcstas_dir = getenv ("MCSTAS") ? getenv ("MCSTAS") : MCSTAS;
  snprintf (dir, sizeof (dir), "%s%c%s", mcstas_dir, MC_PATHSEP_C, "data");
  mccode_ncrystal_add_search_dir (dir, added, sizeof (added));
  snprintf (dir, sizeof (dir), "%s%c%s", mcstas_dir, MC_PATHSEP_C, "contrib");
  mccode_ncrystal_add_search_dir (dir, added, sizeof (added));

  if (added[0])
    MPI_MASTER (printf ("NCrystal: Added to the NCrystal search path: %s\n", added););
}

#ifndef ncrystal_filtertable
/* For versions of NCrystal without ncrystal_filtertable: a dense table, with
   log-spaced wavelengths and two points at each Bragg edge (with the cross
   sections just below and above it). */
typedef struct {
  double wl, wl_eval;
} mccode_ncrystal_xspoint_t;

typedef struct {
  mccode_ncrystal_xspoint_t* points;
  unsigned n, capacity;
} mccode_ncrystal_xspoints_t;

static void
mccode_ncrystal_addxspoint (mccode_ncrystal_xspoints_t* pts, double wl, double wl_eval) {
  if (pts->n == pts->capacity) {
    pts->capacity = 2 * pts->capacity + 1024;
    pts->points = realloc (pts->points, pts->capacity * sizeof (mccode_ncrystal_xspoint_t));
    if (!pts->points) {
      fprintf (stderr, "NCrystal: ERROR: memory allocation failed\n");
      exit (-1);
    }
  }
  pts->points[pts->n].wl = wl;
  pts->points[pts->n].wl_eval = wl_eval;
  ++pts->n;
}

static void
mccode_ncrystal_addbraggedges (mccode_ncrystal_xspoints_t* pts, ncrystal_info_t info) {
  int i, h, k, l, mult;
  double fraction, dspacing, fsquared;
  ncrystal_info_t phase;
  if (ncrystal_info_nphases (info) > 0) {
    for (i = 0; i < ncrystal_info_nphases (info); ++i) {
      phase = ncrystal_info_getphase (info, i, &fraction);
      mccode_ncrystal_addbraggedges (pts, phase);
      ncrystal_unref (&phase);
    }
    return;
  }
  for (i = 0; i < ncrystal_info_nhkl (info); ++i) {
    ncrystal_info_gethkl (info, i, &h, &k, &l, &mult, &dspacing, &fsquared);
    mccode_ncrystal_addxspoint (pts, 2.0 * dspacing, 2.0 * dspacing * (1.0 - 1e-9));
    mccode_ncrystal_addxspoint (pts, 2.0 * dspacing, 2.0 * dspacing * (1.0 + 1e-9));
  }
}

static int
mccode_ncrystal_cmpxspoints (const void* a, const void* b) {
  const mccode_ncrystal_xspoint_t* pa = (const mccode_ncrystal_xspoint_t*)a;
  const mccode_ncrystal_xspoint_t* pb = (const mccode_ncrystal_xspoint_t*)b;
  if (pa->wl != pb->wl)
    return pa->wl < pb->wl ? -1 : 1;
  if (pa->wl_eval != pb->wl_eval)
    return pa->wl_eval < pb->wl_eval ? -1 : 1;
  return 0;
}

/* The table in barn per atom, and the number density: */
static void
mccode_ncrystal_create_xstable (const char* cfgstr, unsigned* n, double** wl, double** xs, double* numberdensity) {
  mccode_ncrystal_xspoints_t pts = { NULL, 0, 0 };
  ncrystal_info_t info = ncrystal_create_info (cfgstr);
  ncrystal_scatter_t scat = ncrystal_create_scatter (cfgstr);
  ncrystal_absorption_t absn = ncrystal_create_absorption (cfgstr);
  double *ekin, *xs_abs;
  unsigned i;
  if (!ncrystal_isnonoriented (ncrystal_cast_scat2proc (scat))) {
    fprintf (stderr, "NCrystal: ERROR: cross section tables are only supported for isotropic materials\n");
    exit (-1);
  }
  *numberdensity = ncrystal_info_getnumberdensity (info);
  mccode_ncrystal_addxspoint (&pts, 0.0, 1e-6);
  for (i = 0; i <= 1400; ++i)
    mccode_ncrystal_addxspoint (&pts, 1e-4 * pow (10.0, 0.005 * i), 1e-4 * pow (10.0, 0.005 * i));
  mccode_ncrystal_addbraggedges (&pts, info);
  qsort (pts.points, pts.n, sizeof (mccode_ncrystal_xspoint_t), mccode_ncrystal_cmpxspoints);
  *n = pts.n;
  *wl = malloc (pts.n * sizeof (double));
  *xs = malloc (pts.n * sizeof (double));
  ekin = malloc (pts.n * sizeof (double));
  xs_abs = malloc (pts.n * sizeof (double));
  if (!*wl || !*xs || !ekin || !xs_abs) {
    fprintf (stderr, "NCrystal: ERROR: memory allocation failed\n");
    exit (-1);
  }
  for (i = 0; i < pts.n; ++i) {
    (*wl)[i] = pts.points[i].wl;
    ekin[i] = ncrystal_wl2ekin (pts.points[i].wl_eval);
  }
  ncrystal_crosssection_nonoriented_many (ncrystal_cast_scat2proc (scat), ekin, pts.n, 1, *xs);
  ncrystal_crosssection_nonoriented_many (ncrystal_cast_abs2proc (absn), ekin, pts.n, 1, xs_abs);
  for (i = 0; i < pts.n; ++i)
    (*xs)[i] += xs_abs[i];
  free (pts.points);
  free (ekin);
  free (xs_abs);
  ncrystal_unref (&info);
  ncrystal_unref (&scat);
  ncrystal_unref (&absn);
}
#endif

void
mccode_init_ncrystal_xstable (mccode_ncrystal_xstable_t* table, const char* cfgstr, const char* compname) {
  double* wl;
  double* xs;
  double factor;
  unsigned i;
  mccode_setup_ncrystal_search_paths ();
#ifdef ncrystal_filtertable
  /* The table in 1/cm, copied to memory allocated here (accessible on GPUs): */
  ncrystal_filtertable (cfgstr, &table->n, &wl, &xs, NULL);
  factor = 100.0;
#else
  /* The table in barn per atom, where barn times atoms per cubic Aa is 1/cm: */
  mccode_ncrystal_create_xstable (cfgstr, &table->n, &wl, &xs, &factor);
  factor *= 100.0;
  MPI_MASTER (printf ("%s: WARNING: NCrystal %s does not provide ncrystal_filtertable yet, so a fallback table is used, which is"
                      " both slower and with less accuracy guarantees (ncrystal_filtertable is planned for NCrystal 4.5.0 and later).\n",
                      compname, ncrystal_version_str ()););
#endif
  table->wl = malloc (table->n * sizeof (double));
  table->macroxs = malloc (table->n * sizeof (double));
  if (!table->wl || !table->macroxs) {
    fprintf (stderr, "%s: ERROR: memory allocation failed\n", compname);
    exit (-1);
  }
  for (i = 0; i < table->n; ++i) {
    table->wl[i] = wl[i];
    table->macroxs[i] = xs[i] * factor;
  }
#ifdef ncrystal_filtertable
  ncrystal_dealloc_doubleptr (wl);
  ncrystal_dealloc_doubleptr (xs);
#else
  free (wl);
  free (xs);
#endif
  MPI_MASTER (printf ("%s: NCrystal %s, cross section table for \"%s\" with %u points\n", compname, ncrystal_version_str (), cfgstr, table->n););
}

double
mccode_eval_ncrystal_xstable (const mccode_ncrystal_xstable_t* table, double wavelength) {
  /* Linear interpolation, where at a discontinuity (two points with the same
     wavelength) the value above it is used. Beyond the last point, the last
     segment is extrapolated linearly (clamped at 0). */
  const unsigned n = table->n;
  const double* wl = table->wl;
  const double* macroxs = table->macroxs;
  unsigned lo, hi, mid;
  double slope, value;
  if (!(wavelength > wl[0]))
    return macroxs[0];
  if (wavelength >= wl[n - 1]) {
    if (!(wl[n - 1] > wl[n - 2]))
      return macroxs[n - 1];
    slope = (macroxs[n - 1] - macroxs[n - 2]) / (wl[n - 1] - wl[n - 2]);
    if (slope == 0.0)
      return macroxs[n - 1];
    value = macroxs[n - 1] + (wavelength - wl[n - 1]) * slope;
    return value > 0.0 ? value : 0.0;
  }
  lo = 0;
  hi = n - 1;
  while (hi - lo > 1) {
    mid = lo + (hi - lo) / 2;
    if (wl[mid] <= wavelength)
      lo = mid;
    else
      hi = mid;
  }
  return macroxs[lo] + ((wavelength - wl[lo]) / (wl[hi] - wl[lo]) * (macroxs[hi] - macroxs[lo]));
}

void
mccode_free_ncrystal_xstable (mccode_ncrystal_xstable_t* table) {
  free (table->wl);
  free (table->macroxs);
  table->wl = NULL;
  table->macroxs = NULL;
  table->n = 0;
}
#line 518 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"


  // The incoherent cross section per atom of an NCrystal material.
  double
  ncrystalsx_determine_sigma_inc (ncrystal_info_t ncobj) {
    unsigned ncomps = ncrystal_info_ncomponents (ncobj);
    double sum = 0.0;
    for (unsigned icomp = 0; icomp < ncomps; ++icomp) {
      double fraction;
      unsigned atomdataidx; // unused
      ncrystal_info_getcomponent (ncobj, icomp, &atomdataidx, &fraction);
      ncrystal_atomdata_t atomdata = ncrystal_create_component_atomdata (ncobj, icomp);
      const char* displaylabel;
      const char* description;
      double mass, incxs, cohsl_fm, absxs;
      unsigned nsubcomponents, zval, aval;
      ncrystal_atomdata_getfields (atomdata, &displaylabel, &description, &mass, &incxs, &cohsl_fm, &absxs, &nsubcomponents, &zval, &aval);
      ncrystal_unref (&atomdata);
      sum += incxs * fraction;
    }
    return sum;
  }

  // Find the crystalline phases (with reflections) of an NCrystal material,
  // recursively for multiphase materials. The first one found is returned in
  // *found (with an extra reference) and its volume fraction in *found_fraction.
  void
  ncrystalsx_find_crystalline_phases (ncrystal_info_t ncobj, double fraction, ncrystal_info_t* found, double* found_fraction, int* nfound) {
    int nphases = ncrystal_info_nphases (ncobj);
    if (nphases > 0) {
      for (int iphase = 0; iphase < nphases; ++iphase) {
        double phase_fraction;
        ncrystal_info_t phase = ncrystal_info_getphase (ncobj, iphase, &phase_fraction);
        ncrystalsx_find_crystalline_phases (phase, fraction * phase_fraction, found, found_fraction, nfound);
        ncrystal_unref (&phase);
      }
    } else if (ncrystal_info_nhkl (ncobj) > 0) {
      if (++(*nfound) == 1) {
        *found = ncobj;
        ncrystal_ref (found);
        *found_fraction = fraction;
      }
    }
  }

  // Fill the table with the reflections of the NCrystal material, like the
  // one read from a reflection file (columns h, k, l, |F|^2 and header).
  void
  read_hkl_table_ncrystal (const char* cfgstr, t_Table* table) {
    mccode_setup_ncrystal_search_paths ();
    ncrystal_scatter_t scat = ncrystal_create_scatter (cfgstr);
    const int nonoriented = ncrystal_isnonoriented (ncrystal_cast_scat2proc (scat));
    ncrystal_unref (&scat);
    if (!nonoriented) {
      fprintf (stderr,
               "Single_crystal: Error: The NCrystal cfg-string \"%s\" must not specify a"
               " crystal orientation (the orientation is defined by the placement of the component)\n",
               cfgstr);
      exit (-1);
    }

    ncrystal_info_t ncobj = ncrystal_create_info (cfgstr);
    ncrystal_info_t crystal;
    double fraction = 0.0;
    int nfound = 0;
    ncrystalsx_find_crystalline_phases (ncobj, 1.0, &crystal, &fraction, &nfound);
    if (nfound != 1) {
      fprintf (stderr, "Single_crystal: Error: The NCrystal material \"%s\" must have exactly one crystalline phase (found %d)\n", cfgstr, nfound);
      exit (-1);
    }

    unsigned spacegroup, n_atoms;
    double lattice_a, lattice_b, lattice_c, alpha, beta, gamma, cell_volume;
    if (!ncrystal_info_getstructure (crystal, &spacegroup, &lattice_a, &lattice_b, &lattice_c, &alpha, &beta, &gamma, &cell_volume, &n_atoms)) {
      fprintf (stderr, "Single_crystal: Error: The NCrystal material \"%s\" does not contain crystal structure\n", cfgstr);
      exit (-1);
    }
    // Single_crystal assumes the density implied by the unit cell, so scale
    // the cross sections to the actual densities:
    const double F2_scale = fraction * ncrystal_info_getnumberdensity (crystal) * cell_volume / n_atoms;
    const double sigma_scale = ncrystal_info_getnumberdensity (ncobj) * cell_volume / n_atoms;
    const double sigma_abs = ncrystal_info_getxsectabsorption (ncobj) * sigma_scale;
    const double sigma_inc = ncrystalsx_determine_sigma_inc (ncobj) * sigma_scale;

    // All reflections, i.e. both (h,k,l) and (-h,-k,-l) for all indices of
    // each group of symmetry equivalent reflections:
    const int ngroups = ncrystal_info_nhkl (crystal);
    long nrows = 0;
    for (int idx = 0; idx < ngroups; ++idx) {
      int h, k, l, mult;
      double dsp, fsq;
      ncrystal_info_gethkl (crystal, idx, &h, &k, &l, &mult, &dsp, &fsq);
      nrows += mult;
    }
    if (!Table_Init (table, nrows, 4)) {
      fprintf (stderr, "Single_crystal: Error: Could not allocate reflection table for \"%s\"\n", cfgstr);
      exit (-1);
    }
    long row = 0;
    for (int idx = 0; idx < ngroups; ++idx) {
      int h, k, l, mult;
      double dsp, fsq;
      ncrystal_info_gethkl (crystal, idx, &h, &k, &l, &mult, &dsp, &fsq);
      int* hh = (int*)malloc (3 * (mult / 2) * sizeof (int));
      if (!hh) {
        fprintf (stderr, "Single_crystal: Error: Could not allocate memory\n");
        exit (-1);
      }
      int* kk = hh + mult / 2;
      int* ll = kk + mult / 2;
      ncrystal_info_gethkl_allindices (crystal, idx, hh, kk, ll);
      if (hh[0] == 0 && kk[0] == 0 && ll[0] == 0) {
        fprintf (stderr, "Single_crystal: Error: The NCrystal material \"%s\" does not provide the individual reflections\n", cfgstr);
        exit (-1);
      }
      for (int i = 0; i < mult / 2; ++i) {
        for (int sign = 1; sign >= -1; sign -= 2) {
          Table_SetElement (table, row, 0, sign * hh[i]);
          Table_SetElement (table, row, 1, sign * kk[i]);
          Table_SetElement (table, row, 2, sign * ll[i]);
          Table_SetElement (table, row, 3, fsq * F2_scale);
          ++row;
        }
      }
      free (hh);
    }

    table->header = (char*)malloc (1024);
    if (!table->header) {
      fprintf (stderr, "Single_crystal: Error: Could not allocate memory\n");
      exit (-1);
    }
    snprintf (table->header, 1024,
              "# lattice_a %.17g\n# lattice_b %.17g\n# lattice_c %.17g\n"
              "# lattice_aa %.17g\n# lattice_bb %.17g\n# lattice_cc %.17g\n"
              "# sigma_abs %.17g\n# sigma_inc %.17g\n# multiplicity %u\n"
              "# column_h 1\n# column_k 2\n# column_l 3\n# column_F2 4\n",
              lattice_a, lattice_b, lattice_c, alpha, beta, gamma, sigma_abs, sigma_inc, n_atoms);

    MPI_MASTER (printf ("Single_crystal: Loading %ld reflections from NCrystal material \"%s\"\n", nrows, cfgstr););
    ncrystal_unref (&crystal);
    ncrystal_unref (&ncobj);
  }

  /* ------------------------------------------------------------------------ */
  int
  read_hkl_data (char* SC_file, struct hkl_info_struct* info, struct hkl_data** hkl_list, double SC_mosaic, double SC_mosaic_a, double SC_mosaic_b,
                 double SC_mosaic_c, double* SC_mosaic_AB) {
    struct hkl_data* list = NULL;
    int size = 0;
    t_Table sTable; /* sample data table structure from SC_file */
    int i = 0;
    double tmp_x, tmp_y, tmp_z;
    char** parsing;
    char flag = 0;
    double nb_atoms = 1;
    char* filename = NULL;

    if (!SC_file || !strlen (SC_file) || !strcmp (SC_file, "NULL") || !strcmp (SC_file, "0")) {
      info->count = 0;
      flag = 1;
    }
    if (!flag) {
      if (strstr (SC_file, ".ncmat") != NULL || strstr (SC_file, "::") != NULL) {
        MPI_MASTER (printf ("Single_crystal: NCrystal cfg-string detected (\"%s\").\n", SC_file););
        read_hkl_table_ncrystal (SC_file, &sTable);
        filename = SC_file;
        info->flag_barns = 1; // NCrystal provides |F|^2 in barns
      } else {
        filename = cif2hkl (SC_file, "--xtal --mode NUC");
        if (filename != SC_file)
          info->flag_barns = 1;            // cif2hkl returns barns
        Table_Read (&sTable, filename, 1); /* read 1st block data from SC_file into sTable*/
      }
      if (sTable.columns < 4) {
        fprintf (stderr, "Single_crystal: Error: The number of columns in %s should be at least %d for [h,k,l,F2]\n", SC_file, 4);
        return (0);
      }
      if (!sTable.rows) {
        fprintf (stderr, "Single_crystal: Error: The number of rows in %s should be at least %d\n", SC_file, 1);
        return (0);
      } else
        size = sTable.rows;

      /* parsing of header */
      parsing
          = Table_ParseHeader (sTable.header, "sigma_abs", "sigma_a ", "sigma_inc", "sigma_i ", "column_h", "column_k", "column_l", "column_F ", "column_F2",
                               "Delta_d/d", "lattice_a ", "lattice_b ", "lattice_c ", "lattice_aa", "lattice_bb", "lattice_cc", "nb_atoms", "multiplicity", NULL);

      if (parsing) {
        if (parsing[0] && !info->sigma_a)
          info->sigma_a = atof (parsing[0]);
        if (parsing[1] && !info->sigma_a)
          info->sigma_a = atof (parsing[1]);
        if (parsing[2] && !info->sigma_i)
          info->sigma_i = atof (parsing[2]);
        if (parsing[3] && !info->sigma_i)
          info->sigma_i = atof (parsing[3]);
        if (parsing[4])
          info->column_order[0] = atoi (parsing[4]);
        if (parsing[5])
          info->column_order[1] = atoi (parsing[5]);
        if (parsing[6])
          info->column_order[2] = atoi (parsing[6]);
        if (parsing[7])
          info->column_order[3] = atoi (parsing[7]);
        if (parsing[8])
          info->column_order[4] = atoi (parsing[8]);
        /* a |F| or |F|^2 unit (barn or fm) in the header overrides the 'barns' parameter */
        for (i = 7; i <= 8; i++)
          if (parsing[i] && (strstr (parsing[i], "barn") || strstr (parsing[i], "fm"))) {
            int hdr_barns = strstr (parsing[i], "barn") != NULL;
            if (hdr_barns != info->flag_barns)
              MPI_MASTER (printf ("Single_crystal: %s: |F|^2 unit in file header is %s, using barns=%d\n", SC_file, hdr_barns ? "barn" : "fm^2", hdr_barns););
            info->flag_barns = hdr_barns;
          }
        if (parsing[9] && info->m_delta_d_d < 0)
          info->m_delta_d_d = atof (parsing[9]);
        if (parsing[10] && !info->m_a)
          info->m_a = atof (parsing[10]);
        if (parsing[11] && !info->m_b)
          info->m_b = atof (parsing[11]);
        if (parsing[12] && !info->m_c)
          info->m_c = atof (parsing[12]);
        if (parsing[13] && !info->m_aa)
          info->m_aa = atof (parsing[13]);
        if (parsing[14] && !info->m_bb)
          info->m_bb = atof (parsing[14]);
        if (parsing[15] && !info->m_cc)
          info->m_cc = atof (parsing[15]);
        if (parsing[16])
          nb_atoms = atof (parsing[16]);
        if (parsing[17])
          nb_atoms = atof (parsing[17]);
        for (i = 0; i <= 17; i++)
          if (parsing[i])
            free (parsing[i]);
        free (parsing);
      }
    }

    if (nb_atoms > 1) {
      info->sigma_a *= nb_atoms;
      info->sigma_i *= nb_atoms;
    }

    /* special cases for the structure definition */
    if (info->m_ax || info->m_ay || info->m_az) {
      info->m_a = 0;
      info->m_aa = 0;
    } /* means we specify by hand the vectors */
    if (info->m_bx || info->m_by || info->m_bz) {
      info->m_b = 0;
      info->m_bb = 0;
    }
    if (info->m_cx || info->m_cy || info->m_cz) {
      info->m_c = 0;
      info->m_cc = 0;
    };

    /* compute the norm from vector a if missing */
    if (info->m_ax || info->m_ay || info->m_az) {
      double as = sqrt (info->m_ax * info->m_ax + info->m_ay * info->m_ay + info->m_az * info->m_az);
      if (!info->m_bx && !info->m_by && !info->m_bz)
        info->m_a = info->m_b = as;
      if (!info->m_cx && !info->m_cy && !info->m_cz)
        info->m_a = info->m_c = as;
    }
    if (info->m_a && !info->m_b)
      info->m_b = info->m_a;
    if (info->m_b && !info->m_c)
      info->m_c = info->m_b;

    /* compute the lattive angles if not set from data file. Not used when in vector mode. */
    if (info->m_a && !info->m_aa)
      info->m_aa = 90;
    if (info->m_aa && !info->m_bb)
      info->m_bb = info->m_aa;
    if (info->m_bb && !info->m_cc)
      info->m_cc = info->m_bb;

    /* parameters consistency checks */
    if (!info->m_ax && !info->m_ay && !info->m_az && !info->m_a) {
      fprintf (stderr, "Single_crystal: Error: Wrong a lattice vector definition\n");
      return (0);
    }
    if (!info->m_bx && !info->m_by && !info->m_bz && !info->m_b) {
      fprintf (stderr, "Single_crystal: Error: Wrong b lattice vector definition\n");
      return (0);
    }
    if (!info->m_cx && !info->m_cy && !info->m_cz && !info->m_c) {
      fprintf (stderr, "Single_crystal: Error: Wrong c lattice vector definition\n");
      return (0);
    }
    if (info->m_aa && info->m_bb && info->m_cc && info->recip) {
      fprintf (stderr, "Single_crystal: Error: Selecting reciprocal cell and angles is unmeaningful\n");
      return (0);
    }

    /* when lengths a,b,c + angles are given (instead of vectors a,b,c) */
    if (info->m_aa && info->m_bb && info->m_cc) {
      MPI_MASTER (printf ("Mode: lengths and angles\n"););
      double as, bs, cs;
      if (info->m_a)
        as = info->m_a;
      else
        as = sqrt (info->m_ax * info->m_ax + info->m_ay * info->m_ay + info->m_az * info->m_az);
      if (info->m_b)
        bs = info->m_b;
      else
        bs = sqrt (info->m_bx * info->m_bx + info->m_by * info->m_by + info->m_bz * info->m_bz);
      if (info->m_c)
        cs = info->m_c;
      else
        cs = sqrt (info->m_cx * info->m_cx + info->m_cy * info->m_cy + info->m_cz * info->m_cz);

      /* Real-space vectors with b along z and a in the yz-plane at the angle
         gamma to b; c then has cos(alpha) along b, cos(beta) against a, and a
         positive x component, which makes (a, b, c) right-handed.  Each vector
         carries its own length: a = as, b = bs, c = cs.  (Before, a was given
         the length bs and b the length as, and alpha/beta were exchanged in c,
         so for a != b every |F(h,k,l)|^2 ended up at the position of (k,h,l).) */
      info->m_bx = 0;
      info->m_by = 0;
      info->m_bz = bs;
      info->m_ax = 0;
      info->m_ay = as * sin (info->m_cc * DEG2RAD);
      info->m_az = as * cos (info->m_cc * DEG2RAD);
      info->m_cz = cs * cos (info->m_aa * DEG2RAD);
      info->m_cy = cs * (cos (info->m_bb * DEG2RAD) - cos (info->m_cc * DEG2RAD) * cos (info->m_aa * DEG2RAD)) / sin (info->m_cc * DEG2RAD);
      info->m_cx = sqrt (cs * cs - info->m_cz * info->m_cz - info->m_cy * info->m_cy);

      MPI_MASTER (
          printf ("Single_crystal: %s structure a=%g b=%g c=%g aa=%g bb=%g cc=%g ", (flag ? "INC" : SC_file), as, bs, cs, info->m_aa, info->m_bb, info->m_cc););
    } else {
      if (!info->recip) {
        MPI_MASTER (printf ("Mode: Direct mode lattice\n");
                    printf ("Single_crystal: %s structure a=[%g,%g,%g] b=[%g,%g,%g] c=[%g,%g,%g] ", (flag ? "INC" : SC_file), info->m_ax, info->m_ay, info->m_az,
                            info->m_bx, info->m_by, info->m_bz, info->m_cx, info->m_cy, info->m_cz););
      } else {
        MPI_MASTER (printf ("Mode: Reciprocal mode lattice\n");
                    printf ("Single_crystal: %s structure a*=[%g,%g,%g] b*=[%g,%g,%g] c*=[%g,%g,%g] ", (flag ? "INC" : SC_file), info->m_ax, info->m_ay,
                            info->m_az, info->m_bx, info->m_by, info->m_bz, info->m_cx, info->m_cy, info->m_cz););
      }
    }
    /* Compute reciprocal or direct lattice vectors. */
    if (!info->recip) {
      vec_prod (tmp_x, tmp_y, tmp_z, info->m_bx, info->m_by, info->m_bz, info->m_cx, info->m_cy, info->m_cz);
      info->V0 = fabs (scalar_prod (info->m_ax, info->m_ay, info->m_az, tmp_x, tmp_y, tmp_z));
      MPI_MASTER (printf ("V0=%g\n", info->V0););

      info->asx = 2 * PI / info->V0 * tmp_x;
      info->asy = 2 * PI / info->V0 * tmp_y;
      info->asz = 2 * PI / info->V0 * tmp_z;
      vec_prod (tmp_x, tmp_y, tmp_z, info->m_cx, info->m_cy, info->m_cz, info->m_ax, info->m_ay, info->m_az);
      info->bsx = 2 * PI / info->V0 * tmp_x;
      info->bsy = 2 * PI / info->V0 * tmp_y;
      info->bsz = 2 * PI / info->V0 * tmp_z;
      vec_prod (tmp_x, tmp_y, tmp_z, info->m_ax, info->m_ay, info->m_az, info->m_bx, info->m_by, info->m_bz);
      info->csx = 2 * PI / info->V0 * tmp_x;
      info->csy = 2 * PI / info->V0 * tmp_y;
      info->csz = 2 * PI / info->V0 * tmp_z;
    } else {
      info->asx = info->m_ax;
      info->asy = info->m_ay;
      info->asz = info->m_az;
      info->bsx = info->m_bx;
      info->bsy = info->m_by;
      info->bsz = info->m_bz;
      info->csx = info->m_cx;
      info->csy = info->m_cy;
      info->csz = info->m_cz;

      vec_prod (tmp_x, tmp_y, tmp_z, info->bsx / (2 * PI), info->bsy / (2 * PI), info->bsz / (2 * PI), info->csx / (2 * PI), info->csy / (2 * PI),
                info->csz / (2 * PI));
      info->V0 = 1 / fabs (scalar_prod (info->asx / (2 * PI), info->asy / (2 * PI), info->asz / (2 * PI), tmp_x, tmp_y, tmp_z));
      MPI_MASTER (printf ("V0=%g\n", info->V0););

      /*compute the direct cell parameters, ofr completeness*/
      info->m_ax = tmp_x * info->V0;
      info->m_ay = tmp_y * info->V0;
      info->m_az = tmp_z * info->V0;
      vec_prod (tmp_x, tmp_y, tmp_z, info->csx / (2 * PI), info->csy / (2 * PI), info->csz / (2 * PI), info->asx / (2 * PI), info->asy / (2 * PI),
                info->asz / (2 * PI));
      info->m_bx = tmp_x * info->V0;
      info->m_by = tmp_y * info->V0;
      info->m_bz = tmp_z * info->V0;
      vec_prod (tmp_x, tmp_y, tmp_z, info->asx / (2 * PI), info->asy / (2 * PI), info->asz / (2 * PI), info->bsx / (2 * PI), info->bsy / (2 * PI),
                info->bsz / (2 * PI));
      info->m_cx = tmp_x * info->V0;
      info->m_cy = tmp_y * info->V0;
      info->m_cz = tmp_z * info->V0;
    }

    if (flag)
      return (-1);

    if (!info->column_order[0] || !info->column_order[1] || !info->column_order[2]) {
      fprintf (stderr, "Single_crystal: Error: Wrong h,k,l column definition\n");
      return (0);
    }
    if (!info->column_order[3] && !info->column_order[4]) {
      fprintf (stderr, "Single_crystal: Error: Wrong F,F2 column definition\n");
      return (0);
    }

    /* allocate hkl_data array */
    list = (struct hkl_data*)malloc (size * sizeof (struct hkl_data));
    if (!list) {
      fprintf (stderr, "Single_crystal: Error allocating reflection list\n");
      return (0);
    }

    for (i = 0; i < size; i++) {
      double h = 0, k = 0, l = 0, F2 = 0;
      double b1[3], b2[3];
      double sig1, sig2, sig3;

      /* get data from table */
      h = Table_Index (sTable, i, info->column_order[0] - 1);
      k = Table_Index (sTable, i, info->column_order[1] - 1);
      l = Table_Index (sTable, i, info->column_order[2] - 1);
      if (info->column_order[3]) {
        F2 = Table_Index (sTable, i, info->column_order[3] - 1);
        F2 *= F2;
      } else if (info->column_order[4])
        F2 = Table_Index (sTable, i, info->column_order[4] - 1);

      list[i].h = h;
      list[i].k = k;
      list[i].l = l;
      list[i].F2 = F2;

      /* Precompute some values */
      list[i].tau_x = h * info->asx + k * info->bsx + l * info->csx;
      list[i].tau_y = h * info->asy + k * info->bsy + l * info->csy;
      list[i].tau_z = h * info->asz + k * info->bsz + l * info->csz;
      list[i].tau = sqrt (list[i].tau_x * list[i].tau_x + list[i].tau_y * list[i].tau_y + list[i].tau_z * list[i].tau_z);
      list[i].u1x = list[i].tau_x / list[i].tau;
      list[i].u1y = list[i].tau_y / list[i].tau;
      list[i].u1z = list[i].tau_z / list[i].tau;
      sig1 = FWHM2RMS * info->m_delta_d_d * list[i].tau;

      /* Find two arbitrary axes perpendicular to tau and each other. */
      normal_vec (&b1[0], &b1[1], &b1[2], list[i].u1x, list[i].u1y, list[i].u1z);
      vec_prod (b2[0], b2[1], b2[2], list[i].u1x, list[i].u1y, list[i].u1z, b1[0], b1[1], b1[2]);

      /* Find the two mosaic axes perpendicular to tau. */
      if (SC_mosaic > 0) {
        /* Use isotropic mosaic. */
        list[i].u2x = b1[0];
        list[i].u2y = b1[1];
        list[i].u2z = b1[2];
        sig2 = FWHM2RMS * list[i].tau * MIN2RAD * SC_mosaic;
        list[i].u3x = b2[0];
        list[i].u3y = b2[1];
        list[i].u3z = b2[2];
        sig3 = FWHM2RMS * list[i].tau * MIN2RAD * SC_mosaic;
      } else if (SC_mosaic_a > 0 && SC_mosaic_b > 0 && SC_mosaic_c > 0) {
        /* Use anisotropic mosaic. */
        fprintf (stderr, "Single_crystal: Warning: you are using an experimental feature:\n"
                         "  anistropic mosaicity. Please examine your data carefully.\n");
        /* compute the jacobian of (tau_v,tau_n) from rotations around the unit cell vectors. */
        struct hkl_data* l = &(list[i]);
        double xia_x, xia_y, xia_z, xib_x, xib_y, xib_z, xic_x, xic_y, xic_z;
        /*input parameters are in arc minutes*/
        double sig_fi_a = SC_mosaic_a * MIN2RAD;
        double sig_fi_b = SC_mosaic_b * MIN2RAD;
        double sig_fi_c = SC_mosaic_c * MIN2RAD;
        if (info->m_a == 0)
          info->m_a = sqrt (scalar_prod (info->m_ax, info->m_ay, info->m_az, info->m_ax, info->m_ay, info->m_az));
        if (info->m_b == 0)
          info->m_b = sqrt (scalar_prod (info->m_bx, info->m_by, info->m_bz, info->m_bx, info->m_by, info->m_bz));
        if (info->m_c == 0)
          info->m_c = sqrt (scalar_prod (info->m_cx, info->m_cy, info->m_cz, info->m_cx, info->m_cy, info->m_cz));

        l->u2x = b1[0];
        l->u2y = b1[1];
        l->u2z = b1[2];
        l->u3x = b2[0];
        l->u3y = b2[1];
        l->u3z = b2[2];

        xia_x = l->tau_x - (M_2_PI * h / info->m_a) * info->asx;
        xia_y = l->tau_y - (M_2_PI * h / info->m_a) * info->asy;
        xia_z = l->tau_z - (M_2_PI * h / info->m_a) * info->asz;
        xib_x = l->tau_x - (M_2_PI * h / info->m_b) * info->bsx;
        xib_y = l->tau_y - (M_2_PI * h / info->m_b) * info->bsy;
        xib_z = l->tau_z - (M_2_PI * h / info->m_b) * info->bsz;
        xic_x = l->tau_x - (M_2_PI * h / info->m_c) * info->csx;
        xic_y = l->tau_y - (M_2_PI * h / info->m_c) * info->csy;
        xic_z = l->tau_z - (M_2_PI * h / info->m_c) * info->csz;

        double xia = sqrt (xia_x * xia_x + xia_y * xia_y + xia_z * xia_z);
        double xib = sqrt (xib_x * xib_x + xib_y * xib_y + xib_z * xib_z);
        double xic = sqrt (xic_x * xic_x + xic_y * xic_y + xic_z * xic_z);

        vec_prod (tmp_x, tmp_y, tmp_z, l->tau_x, l->tau_y, l->tau_z, l->u2x, l->u2y, l->u2z);
        double J_n_fia = xia / info->m_a / l->tau * scalar_prod (info->asx, info->asy, info->asz, tmp_x, tmp_y, tmp_z);
        vec_prod (tmp_x, tmp_y, tmp_z, l->tau_x, l->tau_y, l->tau_z, l->u2x, l->u2y, l->u2z);
        double J_n_fib = xib / info->m_b / l->tau * scalar_prod (info->bsx, info->bsy, info->bsz, tmp_x, tmp_y, tmp_z);
        vec_prod (tmp_x, tmp_y, tmp_z, l->tau_x, l->tau_y, l->tau_z, l->u2x, l->u2y, l->u2z);
        double J_n_fic = xic / info->m_c / l->tau * scalar_prod (info->csx, info->csy, info->csz, tmp_x, tmp_y, tmp_z);

        vec_prod (tmp_x, tmp_y, tmp_z, l->tau_x, l->tau_y, l->tau_z, l->u3x, l->u3y, l->u3z);
        double J_v_fia = xia / info->m_a / l->tau * scalar_prod (info->asx, info->asy, info->asz, tmp_x, tmp_y, tmp_z);
        vec_prod (tmp_x, tmp_y, tmp_z, l->tau_x, l->tau_y, l->tau_z, l->u3x, l->u3y, l->u3z);
        double J_v_fib = xib / info->m_b / l->tau * scalar_prod (info->bsx, info->bsy, info->bsz, tmp_x, tmp_y, tmp_z);
        vec_prod (tmp_x, tmp_y, tmp_z, l->tau_x, l->tau_y, l->tau_z, l->u3x, l->u3y, l->u3z);
        double J_v_fic = xic / info->m_c / l->tau * scalar_prod (info->csx, info->csy, info->csz, tmp_x, tmp_y, tmp_z);

        /*with the jacobian we can compute the sigmas in terms of the orthogonal vectors u2 and u3*/
        sig2 = sig_fi_a * fabs (J_v_fia) + sig_fi_b * fabs (J_v_fib) + sig_fi_c * fabs (J_v_fic);
        sig3 = sig_fi_a * fabs (J_n_fia) + sig_fi_b * fabs (J_n_fib) + sig_fi_c * fabs (J_n_fic);
      } else if (SC_mosaic_AB[0] != 0 && SC_mosaic_AB[1] != 0) {
        if ((SC_mosaic_AB[2] == 0 && SC_mosaic_AB[3] == 0 && SC_mosaic_AB[4] == 0) || (SC_mosaic_AB[5] == 0 && SC_mosaic_AB[6] == 0 && SC_mosaic_AB[7] == 0)) {
          fprintf (stderr, "Single_crystal: Error: in-plane mosaics are specified but one (or both)\n"
                           "  in-plane reciprocal vector is the zero vector\n");
          return (0);
        }
        fprintf (stderr, "Single_crystal: Warning: you are using an experimental feature: \n"
                         "  \"in-plane\" anistropic mosaicity. Please examine your data carefully.\n");

        /*for given reflection in list - compute linear comb of tau_a and tau_b*/
        /*check for not in plane - f.i. check if (tau_a X tau_b).tau_i)==0*/
        struct hkl_data* l = &(list[i]);
        double det, c1 = 0, c2 = 0, sig_tau_c;
        double em_x, em_y, em_z, tmp_x, tmp_y, tmp_z;
        double tau_a[3], tau_b[3];
        /*convert Miller indices to taus*/
        if (info->m_a == 0)
          info->m_a = sqrt (scalar_prod (info->m_ax, info->m_ay, info->m_az, info->m_ax, info->m_ay, info->m_az));
        if (info->m_b == 0)
          info->m_b = sqrt (scalar_prod (info->m_bx, info->m_by, info->m_bz, info->m_bx, info->m_by, info->m_bz));
        if (info->m_c == 0)
          info->m_c = sqrt (scalar_prod (info->m_cx, info->m_cy, info->m_cz, info->m_cx, info->m_cy, info->m_cz));
        tau_a[0] = M_2_PI * ((SC_mosaic_AB[2] / info->m_a) * info->asx + (SC_mosaic_AB[3] / info->m_b) * info->bsx + (SC_mosaic_AB[4] / info->m_c) * info->csx);
        tau_a[1] = M_2_PI * ((SC_mosaic_AB[2] / info->m_a) * info->asy + (SC_mosaic_AB[3] / info->m_b) * info->bsy + (SC_mosaic_AB[4] / info->m_c) * info->csy);
        tau_a[2] = M_2_PI * ((SC_mosaic_AB[2] / info->m_a) * info->asz + (SC_mosaic_AB[3] / info->m_b) * info->bsz + (SC_mosaic_AB[4] / info->m_c) * info->csz);
        tau_b[0] = M_2_PI * ((SC_mosaic_AB[5] / info->m_a) * info->asx + (SC_mosaic_AB[6] / info->m_b) * info->bsx + (SC_mosaic_AB[7] / info->m_c) * info->csx);
        tau_b[1] = M_2_PI * ((SC_mosaic_AB[5] / info->m_a) * info->asy + (SC_mosaic_AB[6] / info->m_b) * info->bsy + (SC_mosaic_AB[7] / info->m_c) * info->csy);
        tau_b[2] = M_2_PI * ((SC_mosaic_AB[5] / info->m_a) * info->asz + (SC_mosaic_AB[6] / info->m_b) * info->bsz + (SC_mosaic_AB[7] / info->m_c) * info->csz);

        /*check determinants to see how we should compute the linear combination of a and b (to match c)*/
        c1 = c2 = 0;
        if ((det = tau_a[0] * tau_b[1] - tau_a[1] * tau_b[0]) != 0) {
          c1 = (l->tau_x * tau_b[1] - l->tau_y * tau_b[0]) / det;
          c2 = (tau_a[0] * l->tau_y - tau_a[1] * l->tau_x) / det;
        } else if ((det = tau_a[1] * tau_b[2] - tau_a[2] * tau_b[1]) != 0) {
          c1 = (l->tau_y * tau_b[2] - l->tau_z * tau_b[1]) / det;
          c2 = (tau_a[1] * l->tau_z - tau_a[2] * l->tau_y) / det;
        } else if ((det = tau_a[0] * tau_b[2] - tau_a[2] * tau_b[0]) != 0) {
          c1 = (l->tau_x * tau_b[2] - l->tau_z * tau_b[0]) / det;
          c2 = (tau_a[0] * l->tau_z - tau_a[2] * l->tau_x) / det;
        }
        if ((c1 == 0) && (c2 == 0)) {
          fprintf (stderr,
                   "Single_crystal: Warning: reflection tau[%i]=(%g %g %g) "
                   "has no component in defined mosaic plane\n",
                   i, l->tau_x, l->tau_y, l->tau_z);
        }
        /*compute linear combination => sig_tau_i = | c1*sig_tau_a + c2*sig_tau_b |  - also add in the minute to radian scaling factor*/;
        sig_tau_c = MIN2RAD * sqrt (c1 * SC_mosaic_AB[0] * c1 * SC_mosaic_AB[0] + c2 * SC_mosaic_AB[1] * c2 * SC_mosaic_AB[1]);
        l->u2x = b1[0];
        l->u2y = b1[1];
        l->u2z = b1[2];
        l->u3x = b2[0];
        l->u3y = b2[1];
        l->u3z = b2[2];

        /*so now let's compute the rotation around planenormal tau_a X tau_b*/
        /*g_bar (unit normal of rotation plane) = tau_a X tau_b / norm(tau_a X tau_b)*/
        vec_prod (tmp_x, tmp_y, tmp_z, tau_a[0], tau_a[1], tau_a[2], tau_b[0], tau_b[1], tau_b[2]);
        vec_prod (em_x, em_y, em_z, l->tau_x, l->tau_y, l->tau_z, tmp_x, tmp_y, tmp_z);
        NORM (em_x, em_y, em_z);
        sig2 = l->tau * sig_tau_c * fabs (scalar_prod (em_x, em_y, em_z, l->u2x, l->u2y, l->u2z));
        sig3 = l->tau * sig_tau_c * fabs (scalar_prod (em_x, em_y, em_z, l->u3x, l->u3y, l->u3z));
        /*protect against collapsing gaussians. These seem to be sensible values.*/
        if (sig2 < 1e-5)
          sig2 = 1e-5;
        if (sig3 < 1e-5)
          sig3 = 1e-5;
      } else {
        fprintf (stderr, "Single_crystal: Error: EITHER mosaic OR (mosaic_a, mosaic_b, mosaic_c)\n"
                         "  must be given and be >0.\n");
        return (0);
      }
      list[i].sig123 = sig1 * sig2 * sig3;
      list[i].m1 = 1 / (2 * sig1 * sig1);
      list[i].m2 = 1 / (2 * sig2 * sig2);
      list[i].m3 = 1 / (2 * sig3 * sig3);
      /* Set Gauss cutoff to 5 times the maximal sigma. */
      if (sig1 > sig2)
        if (sig1 > sig3)
          list[i].cutoff = 5 * sig1;
        else
          list[i].cutoff = 5 * sig3;
      else if (sig2 > sig3)
        list[i].cutoff = 5 * sig2;
      else
        list[i].cutoff = 5 * sig3;
    }
    Table_Free (&sTable);

    /* sort the list with increasing tau */
    qsort (list, i, sizeof (struct hkl_data), SX_list_compare);

    *hkl_list = list;
    info->count = i;

    // remove temporary F2(hkl) file when giving CFL/CIF/ShelX file
    if (filename != SC_file)
      unlink (filename);

    return (info->count);
  } /* read_hkl_data */

  /* ------------------------------------------------------------------------ */
  /* hkl_search
    search the HKL reflections which are on the Ewald sphere
    input:
      L,T,count,V0: constants for all calls
      kix,kiy,kiz: may be different for each call
    this function returns:
      tau_count (return), coh_refl, coh_xsect, T (updated elements in the array up to [j])
   */
  #pragma acc routine
  int
  hkl_search (struct hkl_data* L, void* TT, int count, double V0, double kix, double kiy, double kiz, double tau_max, double* coh_refl, double* coh_xsect) {
    double rho, rho_x, rho_y, rho_z;
    double diff;
    int i, j;
    double ox, oy, oz;
    double b1x, b1y, b1z, b2x, b2y, b2z, kx, ky, kz, nx, ny, nz;
    double n11, n22, n12, det_N, inv_n11, inv_n22, inv_n12, l11, l22, l12, det_L;
    double Bt_D_O_x, Bt_D_O_y, y0x, y0y, alpha;

    double ki = sqrt (kix * kix + kiy * kiy + kiz * kiz);
    int jglobal = -1;
    double coherent_refl, coherent_xsect;

    struct tau_data* T = (struct tau_data*)TT;

    // coherent_refl = *coh_refl;
    // coherent_xsect = *coh_xsect;
    coherent_refl = 0;
    coherent_xsect = 0;

    /* Common factor in coherent cross-section */
    double xsect_factor = pow (2 * PI, 5.0 / 2.0) / (V0 * ki * ki);
    j = 0;
    for (i = 0; i < count; i++) {
      /* Assuming reflections are sorted, stop search when max tau exceeded. */
      if (L[i].tau > tau_max)
        break;
      /* Check if this reciprocal lattice point is close enough to the
         Ewald sphere to make scattering possible. */
      rho_x = kix - L[i].tau_x;
      rho_y = kiy - L[i].tau_y;
      rho_z = kiz - L[i].tau_z;
      rho = sqrt (rho_x * rho_x + rho_y * rho_y + rho_z * rho_z);
      diff = fabs (rho - ki);

      /* Check if scattering is possible (cutoff of Gaussian tails). */
      if (diff <= L[i].cutoff) {
        /* Store reflection. */
        T[j].index = i;
        /* Get ki vector in local coordinates. */
        kx = kix * L[i].u1x + kiy * L[i].u1y + kiz * L[i].u1z;
        ky = kix * L[i].u2x + kiy * L[i].u2y + kiz * L[i].u2z;
        kz = kix * L[i].u3x + kiy * L[i].u3y + kiz * L[i].u3z;
        T[j].rho_x = kx - L[i].tau;
        T[j].rho_y = ky;
        T[j].rho_z = kz;
        T[j].rho = rho;
        /* Compute the tangent plane of the Ewald sphere. */
        nx = T[j].rho_x / T[j].rho;
        ny = T[j].rho_y / T[j].rho;
        nz = T[j].rho_z / T[j].rho;
        ox = (ki - T[j].rho) * nx;
        oy = (ki - T[j].rho) * ny;
        oz = (ki - T[j].rho) * nz;
        T[j].ox = ox;
        T[j].oy = oy;
        T[j].oz = oz;
        /* Compute unit vectors b1 and b2 that span the tangent plane. */
        normal_vec (&b1x, &b1y, &b1z, nx, ny, nz);
        vec_prod (b2x, b2y, b2z, nx, ny, nz, b1x, b1y, b1z);
        T[j].b1x = b1x;
        T[j].b1y = b1y;
        T[j].b1z = b1z;
        T[j].b2x = b2x;
        T[j].b2y = b2y;
        T[j].b2z = b2z;
        /* Compute the 2D projection of the 3D Gauss of the reflection. */
        /* The symmetric 2x2 matrix N describing the 2D gauss. */
        n11 = L[i].m1 * b1x * b1x + L[i].m2 * b1y * b1y + L[i].m3 * b1z * b1z;
        n12 = L[i].m1 * b1x * b2x + L[i].m2 * b1y * b2y + L[i].m3 * b1z * b2z;
        n22 = L[i].m1 * b2x * b2x + L[i].m2 * b2y * b2y + L[i].m3 * b2z * b2z;
        /* The (symmetric) inverse matrix of N. */
        det_N = n11 * n22 - n12 * n12;
        inv_n11 = n22 / det_N;
        inv_n12 = -n12 / det_N;
        inv_n22 = n11 / det_N;
        /* The Cholesky decomposition of 1/2*inv_n (lower triangular L). */
        l11 = sqrt (inv_n11 / 2);
        l12 = inv_n12 / (2 * l11);
        l22 = sqrt (inv_n22 / 2 - l12 * l12);
        T[j].l11 = l11;
        T[j].l12 = l12;
        T[j].l22 = l22;
        det_L = l11 * l22;
        /* The product B^T D o. */
        Bt_D_O_x = b1x * L[i].m1 * ox + b1y * L[i].m2 * oy + b1z * L[i].m3 * oz;
        Bt_D_O_y = b2x * L[i].m1 * ox + b2y * L[i].m2 * oy + b2z * L[i].m3 * oz;
        /* Center of 2D Gauss in plane coordinates. */
        y0x = -(Bt_D_O_x * inv_n11 + Bt_D_O_y * inv_n12);
        y0y = -(Bt_D_O_x * inv_n12 + Bt_D_O_y * inv_n22);
        T[j].y0x = y0x;
        T[j].y0y = y0y;
        /* Factor alpha for the distance of the 2D Gauss from the origin. */
        alpha = L[i].m1 * ox * ox + L[i].m2 * oy * oy + L[i].m3 * oz * oz - (y0x * y0x * n11 + y0y * y0y * n22 + 2 * y0x * y0y * n12);
        T[j].refl = xsect_factor * det_L * exp (-alpha) / L[i].sig123; /* intensity of that Bragg */
        *coh_refl += T[j].refl;                                        /* total scatterable intensity*/
        T[j].xsect = T[j].refl * L[i].F2;
        *coh_xsect += T[j].xsect;
        j++;
      }
      /*protect against tau shortlist buffer overrrun*/
      if (j == MCSX_REFL_SLIST_SIZE) {
        break;
      }
    } /* end for */
    return (j); // this is 'tau_count', i.e. number of reachable reflections
  } /* end hkl_search */

  #pragma acc routine
  int
  hkl_select (struct tau_data* T, int tau_count, double coh_refl, double* sum, _class_particle* _particle) {
    int j;
    double r = rand0max (coh_refl);
    *sum = 0;
    for (j = 0; j < tau_count; j++) {
      *sum += T[j].refl;
      if (*sum > r)
        break;
    }
    return j;
  }

  /* Functions for "reorientation", powder and PG modes */
  /* Powder, forward */
  #pragma acc routine
  void
  randrotate (double* nx, double* ny, double* nz, double a, double b, double c) {
    double x1, y1, z1, x2, y2, z2;
    rotate (x1, y1, z1, *nx, *ny, *nz, a, 1, 0, 0); /* <1> = rot(<n>,a) */
    rotate (x2, y2, z2, x1, y1, z1, b, 0, 1, 0);    /* <2> = rot(<1>,b) */
    rotate (*nx, *ny, *nz, x2, y2, z2, c, 0, 0, 1); /* <n> = rot(<2>,c) */
  }
  /* Powder, back */
  #pragma acc routine
  void
  randderotate (double* nx, double* ny, double* nz, double a, double b, double c) {
    double x1, y1, z1, x2, y2, z2;
    rotate (x1, y1, z1, *nx, *ny, *nz, -c, 0, 0, 1);
    rotate (x2, y2, z2, x1, y1, z1, -b, 0, 1, 0);
    rotate (*nx, *ny, *nz, x2, y2, z2, -a, 1, 0, 0);
  }
  /* PG, forward */
  #pragma acc routine
  void
  PGrotate (double* nx, double* ny, double* nz, double a, double csx, double csy, double csz) {
    /* Currently assumes c-axis along 'x', ought to be generalized... */
    double nvx, nvy, nvz;
    rotate (nvx, nvy, nvz, *nx, *ny, *nz, a, csx, csy, csz);
    *nx = nvx;
    *ny = nvy;
    *nz = nvz;
  }
  /* PG, back */
  #pragma acc routine
  void
  PGderotate (double* nx, double* ny, double* nz, double a, double csx, double csy, double csz) {
    /* Currently assumes c-axis along 'x', ought to be generalized... */
    double nvx, nvy, nvz;
    rotate (nvx, nvy, nvz, *nx, *ny, *nz, -a, csx, csy, csz);
    *nx = nvx;
    *ny = nvy;
    *nz = nvz;
  }

  #pragma acc routine
  /* rotate vector counterclockwise */
  void
  vec_rotate_2d (double* x, double* y, double angle) {
    double c, s;
    double newx, newy;

    c = cos (angle);
    s = sin (angle);

    newx = *x * c - *y * s;
    newy = *x * s + *y * c;

    *x = newx;
    *y = newy;
  }

  #endif /* !SINGLE_CRYSTAL_DECL */
#line 14632 "./Test_SX.c"



/* ************************************************************************** */
/*             End of SHARE user declarations for all components              */
/* ************************************************************************** */


/* ********************** component definition declarations. **************** */

/* component Origin=Progress_bar() [1] DECLARE */
/* Parameter definition for component type 'Progress_bar' */
struct _struct_Progress_bar_parameters {
  /* Component type 'Progress_bar' setting parameters */
  char profile[16384];
  MCNUM percent;
  MCNUM flag_save;
  MCNUM minutes;
  /* Component type 'Progress_bar' private parameters */
  double  IntermediateCnts;
  time_t  StartTime;
  time_t  EndTime;
  time_t  CurrentTime;
  char  infostring[64];
}; /* _struct_Progress_bar_parameters */
typedef struct _struct_Progress_bar_parameters _class_Progress_bar_parameters;

/* Parameters for component type 'Progress_bar' */
struct _struct_Progress_bar {
  char     _name[256]; /* e.g. Origin */
  char     _type[256]; /* Progress_bar */
  long     _index; /* e.g. 1 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_Progress_bar_parameters _parameters;
};
typedef struct _struct_Progress_bar _class_Progress_bar;
_class_Progress_bar _Origin_var;
#pragma acc declare create ( _Origin_var )

/* component Source=Source_gen() [2] DECLARE */
/* Parameter definition for component type 'Source_gen' */
struct _struct_Source_gen_parameters {
  /* Component type 'Source_gen' setting parameters */
  char flux_file[16384];
  char xdiv_file[16384];
  char ydiv_file[16384];
  MCNUM radius;
  MCNUM dist;
  MCNUM focus_xw;
  MCNUM focus_yh;
  MCNUM focus_aw;
  MCNUM focus_ah;
  MCNUM E0;
  MCNUM dE;
  MCNUM lambda0;
  MCNUM dlambda;
  MCNUM I1;
  MCNUM yheight;
  MCNUM xwidth;
  MCNUM verbose;
  MCNUM T1;
  MCNUM flux_file_perAA;
  MCNUM flux_file_log;
  MCNUM Lmin;
  MCNUM Lmax;
  MCNUM Emin;
  MCNUM Emax;
  MCNUM T2;
  MCNUM I2;
  MCNUM T3;
  MCNUM I3;
  MCNUM zdepth;
  int target_index;
  /* Component type 'Source_gen' private parameters */
  double  p_in;
  double  lambda1;
  double  lambda2;
  double  lambda3;
  t_Table  pTable;
  t_Table  pTable_x;
  t_Table  pTable_y;
  double  pTable_xmin;
  double  pTable_xmax;
  double  pTable_xsum;
  double  pTable_ymin;
  double  pTable_ymax;
  double  pTable_ysum;
  double  pTable_dxmin;
  double  pTable_dxmax;
  double  pTable_dymin;
  double  pTable_dymax;
}; /* _struct_Source_gen_parameters */
typedef struct _struct_Source_gen_parameters _class_Source_gen_parameters;

/* Parameters for component type 'Source_gen' */
struct _struct_Source_gen {
  char     _name[256]; /* e.g. Source */
  char     _type[256]; /* Source_gen */
  long     _index; /* e.g. 2 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_Source_gen_parameters _parameters;
};
typedef struct _struct_Source_gen _class_Source_gen;
_class_Source_gen _Source_var;
#pragma acc declare create ( _Source_var )

/* component PSD=PSD_monitor() [3] DECLARE */
/* Parameter definition for component type 'PSD_monitor' */
struct _struct_PSD_monitor_parameters {
  /* Component type 'PSD_monitor' setting parameters */
  int nx;
  int ny;
  char filename[16384];
  MCNUM xmin;
  MCNUM xmax;
  MCNUM ymin;
  MCNUM ymax;
  MCNUM xwidth;
  MCNUM yheight;
  int restore_neutron;
  int nowritefile;
  /* Component type 'PSD_monitor' private parameters */
  DArray2d  PSD_N;
  DArray2d  PSD_p;
  DArray2d  PSD_p2;
}; /* _struct_PSD_monitor_parameters */
typedef struct _struct_PSD_monitor_parameters _class_PSD_monitor_parameters;

/* Parameters for component type 'PSD_monitor' */
struct _struct_PSD_monitor {
  char     _name[256]; /* e.g. PSD */
  char     _type[256]; /* PSD_monitor */
  long     _index; /* e.g. 3 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_PSD_monitor_parameters _parameters;
};
typedef struct _struct_PSD_monitor _class_PSD_monitor;
_class_PSD_monitor _PSD_var;
#pragma acc declare create ( _PSD_var )

/* component sample_cradle=Arm() [4] DECLARE */
/* Parameter definition for component type 'Arm' */
struct _struct_Arm_parameters {
  char Arm_has_no_parameters;
}; /* _struct_Arm_parameters */
typedef struct _struct_Arm_parameters _class_Arm_parameters;

/* Parameters for component type 'Arm' */
struct _struct_Arm {
  char     _name[256]; /* e.g. sample_cradle */
  char     _type[256]; /* Arm */
  long     _index; /* e.g. 4 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_Arm_parameters _parameters;
};
typedef struct _struct_Arm _class_Arm;
_class_Arm _sample_cradle_var;
#pragma acc declare create ( _sample_cradle_var )

/* component SX=Single_crystal() [5] DECLARE */
/* Parameter definition for component type 'Single_crystal' */
struct _struct_Single_crystal_parameters {
  /* Component type 'Single_crystal' setting parameters */
  char reflections[16384];
  char geometry[16384];
  MCNUM mosaic_AB[8];
  MCNUM xwidth;
  MCNUM yheight;
  MCNUM zdepth;
  MCNUM radius;
  MCNUM delta_d_d;
  MCNUM mosaic;
  MCNUM mosaic_a;
  MCNUM mosaic_b;
  MCNUM mosaic_c;
  MCNUM recip_cell;
  MCNUM barns;
  MCNUM ax;
  MCNUM ay;
  MCNUM az;
  MCNUM bx;
  MCNUM by;
  MCNUM bz;
  MCNUM cx;
  MCNUM cy;
  MCNUM cz;
  MCNUM p_transmit;
  MCNUM sigma_abs;
  MCNUM sigma_inc;
  MCNUM aa;
  MCNUM bb;
  MCNUM cc;
  MCNUM order;
  MCNUM extra_order;
  MCNUM RX;
  MCNUM RY;
  MCNUM powder;
  MCNUM PG;
  MCNUM deltak;
  /* Component type 'Single_crystal' private parameters */
  struct hkl_info_struct  hkl_info;
  mccode_mesh_struct  mesh;
  struct hkl_data*  hkl_list;
  struct tau_data  tau_list[MCSX_REFL_SLIST_SIZE];
}; /* _struct_Single_crystal_parameters */
typedef struct _struct_Single_crystal_parameters _class_Single_crystal_parameters;

/* Parameters for component type 'Single_crystal' */
struct _struct_Single_crystal {
  char     _name[256]; /* e.g. SX */
  char     _type[256]; /* Single_crystal */
  long     _index; /* e.g. 5 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_Single_crystal_parameters _parameters;
};
typedef struct _struct_Single_crystal _class_Single_crystal;
_class_Single_crystal _SX_var;
#pragma acc declare create ( _SX_var )

/* component Full_mon=PSD_monitor_4PI() [6] DECLARE */
/* Parameter definition for component type 'PSD_monitor_4PI' */
struct _struct_PSD_monitor_4PI_parameters {
  /* Component type 'PSD_monitor_4PI' setting parameters */
  int nx;
  int ny;
  char filename[16384];
  int nowritefile;
  MCNUM radius;
  int restore_neutron;
  /* Component type 'PSD_monitor_4PI' private parameters */
  DArray2d  PSD_N;
  DArray2d  PSD_p;
  DArray2d  PSD_p2;
}; /* _struct_PSD_monitor_4PI_parameters */
typedef struct _struct_PSD_monitor_4PI_parameters _class_PSD_monitor_4PI_parameters;

/* Parameters for component type 'PSD_monitor_4PI' */
struct _struct_PSD_monitor_4PI {
  char     _name[256]; /* e.g. Full_mon */
  char     _type[256]; /* PSD_monitor_4PI */
  long     _index; /* e.g. 6 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_PSD_monitor_4PI_parameters _parameters;
};
typedef struct _struct_PSD_monitor_4PI _class_PSD_monitor_4PI;
_class_PSD_monitor_4PI _Full_mon_var;
#pragma acc declare create ( _Full_mon_var )

_class_PSD_monitor_4PI _Sph_tun_var;
#pragma acc declare create ( _Sph_tun_var )

_class_PSD_monitor _PSDBS_var;
#pragma acc declare create ( _PSDBS_var )

/* component BeamStop=Beamstop() [9] DECLARE */
/* Parameter definition for component type 'Beamstop' */
struct _struct_Beamstop_parameters {
  /* Component type 'Beamstop' setting parameters */
  MCNUM xmin;
  MCNUM xmax;
  MCNUM ymin;
  MCNUM ymax;
  MCNUM xwidth;
  MCNUM yheight;
  MCNUM radius;
}; /* _struct_Beamstop_parameters */
typedef struct _struct_Beamstop_parameters _class_Beamstop_parameters;

/* Parameters for component type 'Beamstop' */
struct _struct_Beamstop {
  char     _name[256]; /* e.g. BeamStop */
  char     _type[256]; /* Beamstop */
  long     _index; /* e.g. 9 index in TRACE list */
  Coords   _position_absolute;
  Coords   _position_relative; /* wrt PREVIOUS */
  Rotation _rotation_absolute;
  Rotation _rotation_relative; /* wrt PREVIOUS */
  int      _rotation_is_identity;
  int      _position_relative_is_zero;
  _class_Beamstop_parameters _parameters;
};
typedef struct _struct_Beamstop _class_Beamstop;
_class_Beamstop _BeamStop_var;
#pragma acc declare create ( _BeamStop_var )

_class_PSD_monitor_4PI _Sph_mon_var;
#pragma acc declare create ( _Sph_mon_var )

_class_PSD_monitor_4PI _Sph_coh_var;
#pragma acc declare create ( _Sph_coh_var )

_class_PSD_monitor_4PI _Sph_inc_var;
#pragma acc declare create ( _Sph_inc_var )

int mcNUMCOMP = 12;

/* User declarations from instrument definition. Can define functions. */
#line 42 "Test_SX.instr"
  int DirectBeam;
  #pragma acc declare create(DirectBeam)
#line 14963 "./Test_SX.c"

#undef compcurname
#undef compcurtype
#undef compcurindex
/* end of instrument 'Test_SX' and components DECLARE */

/* *****************************************************************************
* instrument 'Test_SX' and components INITIALISE
***************************************************************************** */

double index_getdistance(int first_index, int second_index)
/* Calculate the distance two components from their indexes*/
{
  return coords_len(coords_sub(POS_A_COMP_INDEX(first_index), POS_A_COMP_INDEX(second_index)));
}

double getdistance(char* first_component, char* second_component)
/* Calculate the distance between two named components */
{
  int first_index = _getcomp_index(first_component);
  int second_index = _getcomp_index(second_component);
  return index_getdistance(first_index, second_index);
}

double checked_setpos_getdistance(int current_index, char* first_component, char* second_component)
/* Calculate the distance between two named components at *_setpos() time, with component index checking */
{
  int first_index = _getcomp_index(first_component);
  int second_index = _getcomp_index(second_component);
  if (first_index >= current_index || second_index >= current_index) {
    printf("setpos_getdistance can only be used with the names of components before the current one!\n");
    return 0;
  }
  return index_getdistance(first_index, second_index);
}
#define setpos_getdistance(first, second) checked_setpos_getdistance(current_setpos_index, first, second)

/* component Origin=Progress_bar() SETTING, POSITION/ROTATION */
int _Origin_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Origin_setpos] component Origin=Progress_bar() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp:58]");
  stracpy(_Origin_var._name, "Origin", 16384);
  stracpy(_Origin_var._type, "Progress_bar", 16384);
  _Origin_var._index=1;
  int current_setpos_index = 1;
#line 39 "Test_SX.instr"
  if("NULL" && strlen("NULL"))
    stracpy(_Origin_var._parameters.profile, "NULL" ? "NULL" : "", 16384);
  else 
  _Origin_var._parameters.profile[0]='\0';
#line 39 "Test_SX.instr"
  _Origin_var._parameters.percent = 10;
#line 39 "Test_SX.instr"
  _Origin_var._parameters.flag_save = 0;
#line 39 "Test_SX.instr"
  _Origin_var._parameters.minutes = 0;
#line 15020 "./Test_SX.c"


  /* component Origin=Progress_bar() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(_Origin_var._rotation_absolute,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15032 "./Test_SX.c"
    rot_copy(_Origin_var._rotation_relative, _Origin_var._rotation_absolute);
    _Origin_var._rotation_is_identity =  rot_test_identity(_Origin_var._rotation_relative);
    _Origin_var._position_absolute = coords_set(
#line 63 "Test_SX.instr"
      0, 0, 0);
#line 15038 "./Test_SX.c"
    tc1 = coords_neg(_Origin_var._position_absolute);
    _Origin_var._position_relative = rot_apply(_Origin_var._rotation_absolute, tc1);
  } /* Origin=Progress_bar() AT ROTATED */
  DEBUG_COMPONENT("Origin", _Origin_var._position_absolute, _Origin_var._rotation_absolute);
  instrument->_position_absolute[1] = _Origin_var._position_absolute;
  instrument->_position_relative[1] = _Origin_var._position_relative;
    _Origin_var._position_relative_is_zero =  coords_test_zero(_Origin_var._position_relative);
  instrument->counter_N[1]  = instrument->counter_P[1] = instrument->counter_P2[1] = 0;
  instrument->counter_AbsorbProp[1]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0000_Origin", _Origin_var._position_absolute, _Origin_var._rotation_absolute, "Progress_bar");
        mccomp_param_nexus(nxhandle,"0000_Origin", "profile", "NULL", "NULL", "char*");
        mccomp_param_nexus(nxhandle,"0000_Origin", "percent", "10", "10","MCNUM");
        mccomp_param_nexus(nxhandle,"0000_Origin", "flag_save", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0000_Origin", "minutes", "0", "0","MCNUM");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Origin_setpos */

/* component Source=Source_gen() SETTING, POSITION/ROTATION */
int _Source_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Source_setpos] component Source=Source_gen() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp:204]");
  stracpy(_Source_var._name, "Source", 16384);
  stracpy(_Source_var._type, "Source_gen", 16384);
  _Source_var._index=2;
  int current_setpos_index = 2;
#line 129 "Test_SX.instr"
  if("NULL" && strlen("NULL"))
    stracpy(_Source_var._parameters.flux_file, "NULL" ? "NULL" : "", 16384);
  else 
  _Source_var._parameters.flux_file[0]='\0';
#line 129 "Test_SX.instr"
  if("NULL" && strlen("NULL"))
    stracpy(_Source_var._parameters.xdiv_file, "NULL" ? "NULL" : "", 16384);
  else 
  _Source_var._parameters.xdiv_file[0]='\0';
#line 129 "Test_SX.instr"
  if("NULL" && strlen("NULL"))
    stracpy(_Source_var._parameters.ydiv_file, "NULL" ? "NULL" : "", 16384);
  else 
  _Source_var._parameters.ydiv_file[0]='\0';
#line 67 "Test_SX.instr"
  _Source_var._parameters.radius = 0.11;
#line 67 "Test_SX.instr"
  _Source_var._parameters.dist = _instrument_var._parameters.L1;
#line 67 "Test_SX.instr"
  _Source_var._parameters.focus_xw = 0.01;
#line 67 "Test_SX.instr"
  _Source_var._parameters.focus_yh = 0.01;
#line 130 "Test_SX.instr"
  _Source_var._parameters.focus_aw = 0;
#line 130 "Test_SX.instr"
  _Source_var._parameters.focus_ah = 0;
#line 131 "Test_SX.instr"
  _Source_var._parameters.E0 = 0;
#line 131 "Test_SX.instr"
  _Source_var._parameters.dE = 0;
#line 68 "Test_SX.instr"
  _Source_var._parameters.lambda0 = _instrument_var._parameters.lambda;
#line 68 "Test_SX.instr"
  _Source_var._parameters.dlambda = _instrument_var._parameters.dlambda / 2.0;
#line 69 "Test_SX.instr"
  _Source_var._parameters.I1 = 5.32e13;
#line 132 "Test_SX.instr"
  _Source_var._parameters.yheight = 0.1;
#line 132 "Test_SX.instr"
  _Source_var._parameters.xwidth = 0.1;
#line 132 "Test_SX.instr"
  _Source_var._parameters.verbose = 0;
#line 69 "Test_SX.instr"
  _Source_var._parameters.T1 = 229.6;
#line 133 "Test_SX.instr"
  _Source_var._parameters.flux_file_perAA = 0;
#line 133 "Test_SX.instr"
  _Source_var._parameters.flux_file_log = 0;
#line 134 "Test_SX.instr"
  _Source_var._parameters.Lmin = 0;
#line 134 "Test_SX.instr"
  _Source_var._parameters.Lmax = 0;
#line 134 "Test_SX.instr"
  _Source_var._parameters.Emin = 0;
#line 134 "Test_SX.instr"
  _Source_var._parameters.Emax = 0;
#line 69 "Test_SX.instr"
  _Source_var._parameters.T2 = 1102;
#line 69 "Test_SX.instr"
  _Source_var._parameters.I2 = 4.37e12;
#line 69 "Test_SX.instr"
  _Source_var._parameters.T3 = 437.1;
#line 69 "Test_SX.instr"
  _Source_var._parameters.I3 = 3.84e13;
#line 134 "Test_SX.instr"
  _Source_var._parameters.zdepth = 0;
#line 134 "Test_SX.instr"
  _Source_var._parameters.target_index = 1;
#line 15143 "./Test_SX.c"


  /* component Source=Source_gen() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15155 "./Test_SX.c"
    rot_mul(tr1, _Origin_var._rotation_absolute, _Source_var._rotation_absolute);
    rot_transpose(_Origin_var._rotation_absolute, tr1);
    rot_mul(_Source_var._rotation_absolute, tr1, _Source_var._rotation_relative);
    _Source_var._rotation_is_identity =  rot_test_identity(_Source_var._rotation_relative);
    tc1 = coords_set(
#line 70 "Test_SX.instr"
      0, 0, 0);
#line 15163 "./Test_SX.c"
    rot_transpose(_Origin_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _Source_var._position_absolute = coords_add(_Origin_var._position_absolute, tc2);
    tc1 = coords_sub(_Origin_var._position_absolute, _Source_var._position_absolute);
    _Source_var._position_relative = rot_apply(_Source_var._rotation_absolute, tc1);
  } /* Source=Source_gen() AT ROTATED */
  DEBUG_COMPONENT("Source", _Source_var._position_absolute, _Source_var._rotation_absolute);
  instrument->_position_absolute[2] = _Source_var._position_absolute;
  instrument->_position_relative[2] = _Source_var._position_relative;
    _Source_var._position_relative_is_zero =  coords_test_zero(_Source_var._position_relative);
  instrument->counter_N[2]  = instrument->counter_P[2] = instrument->counter_P2[2] = 0;
  instrument->counter_AbsorbProp[2]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0001_Source", _Source_var._position_absolute, _Source_var._rotation_absolute, "Source_gen");
        mccomp_param_nexus(nxhandle,"0001_Source", "flux_file", "NULL", "NULL", "char*");
        mccomp_param_nexus(nxhandle,"0001_Source", "xdiv_file", "NULL", "NULL", "char*");
        mccomp_param_nexus(nxhandle,"0001_Source", "ydiv_file", "NULL", "NULL", "char*");
        mccomp_param_nexus(nxhandle,"0001_Source", "radius", "0.0", "0.11","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "dist", "0", "_instrument_var._parameters.L1","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "focus_xw", "0.045", "0.01","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "focus_yh", "0.12", "0.01","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "focus_aw", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "focus_ah", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "E0", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "dE", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "lambda0", "0", "_instrument_var._parameters.lambda","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "dlambda", "0", "_instrument_var._parameters.dlambda / 2.0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "I1", "1", "5.32e13","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "yheight", "0.1", "0.1","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "xwidth", "0.1", "0.1","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "verbose", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "T1", "0", "229.6","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "flux_file_perAA", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "flux_file_log", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "Lmin", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "Lmax", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "Emin", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "Emax", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "T2", "0", "1102","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "I2", "0", "4.37e12","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "T3", "0", "437.1","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "I3", "0", "3.84e13","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "zdepth", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0001_Source", "target_index", "1", "1","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Source_setpos */

/* component PSD=PSD_monitor() SETTING, POSITION/ROTATION */
int _PSD_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_PSD_setpos] component PSD=PSD_monitor() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:62]");
  stracpy(_PSD_var._name, "PSD", 16384);
  stracpy(_PSD_var._type, "PSD_monitor", 16384);
  _PSD_var._index=3;
  int current_setpos_index = 3;
#line 48 "Test_SX.instr"
  _PSD_var._parameters.nx = 90;
#line 48 "Test_SX.instr"
  _PSD_var._parameters.ny = 90;
#line 73 "Test_SX.instr"
  if("incoming" && strlen("incoming"))
    stracpy(_PSD_var._parameters.filename, "incoming" ? "incoming" : "", 16384);
  else 
  _PSD_var._parameters.filename[0]='\0';
#line 49 "Test_SX.instr"
  _PSD_var._parameters.xmin = -0.05;
#line 49 "Test_SX.instr"
  _PSD_var._parameters.xmax = 0.05;
#line 49 "Test_SX.instr"
  _PSD_var._parameters.ymin = -0.05;
#line 49 "Test_SX.instr"
  _PSD_var._parameters.ymax = 0.05;
#line 73 "Test_SX.instr"
  _PSD_var._parameters.xwidth = 0.02;
#line 73 "Test_SX.instr"
  _PSD_var._parameters.yheight = 0.02;
#line 50 "Test_SX.instr"
  _PSD_var._parameters.restore_neutron = 0;
#line 50 "Test_SX.instr"
  _PSD_var._parameters.nowritefile = 0;
#line 15253 "./Test_SX.c"


  /* component PSD=PSD_monitor() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15265 "./Test_SX.c"
    rot_mul(tr1, _Origin_var._rotation_absolute, _PSD_var._rotation_absolute);
    rot_transpose(_Source_var._rotation_absolute, tr1);
    rot_mul(_PSD_var._rotation_absolute, tr1, _PSD_var._rotation_relative);
    _PSD_var._rotation_is_identity =  rot_test_identity(_PSD_var._rotation_relative);
    tc1 = coords_set(
#line 74 "Test_SX.instr"
      0, 0, _instrument_var._parameters.L1 -0.02);
#line 15273 "./Test_SX.c"
    rot_transpose(_Origin_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _PSD_var._position_absolute = coords_add(_Origin_var._position_absolute, tc2);
    tc1 = coords_sub(_Source_var._position_absolute, _PSD_var._position_absolute);
    _PSD_var._position_relative = rot_apply(_PSD_var._rotation_absolute, tc1);
  } /* PSD=PSD_monitor() AT ROTATED */
  DEBUG_COMPONENT("PSD", _PSD_var._position_absolute, _PSD_var._rotation_absolute);
  instrument->_position_absolute[3] = _PSD_var._position_absolute;
  instrument->_position_relative[3] = _PSD_var._position_relative;
    _PSD_var._position_relative_is_zero =  coords_test_zero(_PSD_var._position_relative);
  instrument->counter_N[3]  = instrument->counter_P[3] = instrument->counter_P2[3] = 0;
  instrument->counter_AbsorbProp[3]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0002_PSD", _PSD_var._position_absolute, _PSD_var._rotation_absolute, "PSD_monitor");
        mccomp_param_nexus(nxhandle,"0002_PSD", "nx", "90", "90","int");
        mccomp_param_nexus(nxhandle,"0002_PSD", "ny", "90", "90","int");
        mccomp_param_nexus(nxhandle,"0002_PSD", "filename", 0, "incoming", "char*");
        mccomp_param_nexus(nxhandle,"0002_PSD", "xmin", "-0.05", "-0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0002_PSD", "xmax", "0.05", "0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0002_PSD", "ymin", "-0.05", "-0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0002_PSD", "ymax", "0.05", "0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0002_PSD", "xwidth", "0", "0.02","MCNUM");
        mccomp_param_nexus(nxhandle,"0002_PSD", "yheight", "0", "0.02","MCNUM");
        mccomp_param_nexus(nxhandle,"0002_PSD", "restore_neutron", "0", "0","int");
        mccomp_param_nexus(nxhandle,"0002_PSD", "nowritefile", "0", "0","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _PSD_setpos */

/* component sample_cradle=Arm() SETTING, POSITION/ROTATION */
int _sample_cradle_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_sample_cradle_setpos] component sample_cradle=Arm() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Arm.comp:52]");
  stracpy(_sample_cradle_var._name, "sample_cradle", 16384);
  stracpy(_sample_cradle_var._type, "Arm", 16384);
  _sample_cradle_var._index=4;
  int current_setpos_index = 4;
  /* component sample_cradle=Arm() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15328 "./Test_SX.c"
    rot_mul(tr1, _Origin_var._rotation_absolute, _sample_cradle_var._rotation_absolute);
    rot_transpose(_PSD_var._rotation_absolute, tr1);
    rot_mul(_sample_cradle_var._rotation_absolute, tr1, _sample_cradle_var._rotation_relative);
    _sample_cradle_var._rotation_is_identity =  rot_test_identity(_sample_cradle_var._rotation_relative);
    tc1 = coords_set(
#line 78 "Test_SX.instr"
      0, 0, _instrument_var._parameters.L1);
#line 15336 "./Test_SX.c"
    rot_transpose(_Origin_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _sample_cradle_var._position_absolute = coords_add(_Origin_var._position_absolute, tc2);
    tc1 = coords_sub(_PSD_var._position_absolute, _sample_cradle_var._position_absolute);
    _sample_cradle_var._position_relative = rot_apply(_sample_cradle_var._rotation_absolute, tc1);
  } /* sample_cradle=Arm() AT ROTATED */
  DEBUG_COMPONENT("sample_cradle", _sample_cradle_var._position_absolute, _sample_cradle_var._rotation_absolute);
  instrument->_position_absolute[4] = _sample_cradle_var._position_absolute;
  instrument->_position_relative[4] = _sample_cradle_var._position_relative;
    _sample_cradle_var._position_relative_is_zero =  coords_test_zero(_sample_cradle_var._position_relative);
  instrument->counter_N[4]  = instrument->counter_P[4] = instrument->counter_P2[4] = 0;
  instrument->counter_AbsorbProp[4]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0003_sample_cradle", _sample_cradle_var._position_absolute, _sample_cradle_var._rotation_absolute, "Arm");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _sample_cradle_setpos */

/* component SX=Single_crystal() SETTING, POSITION/ROTATION */
int _SX_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_SX_setpos] component SX=Single_crystal() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp:1342]");
  stracpy(_SX_var._name, "SX", 16384);
  stracpy(_SX_var._type, "Single_crystal", 16384);
  _SX_var._index=5;
  int current_setpos_index = 5;
#line 80 "Test_SX.instr"
  if(_instrument_var._parameters.reflections && strlen(_instrument_var._parameters.reflections))
    stracpy(_SX_var._parameters.reflections, _instrument_var._parameters.reflections ? _instrument_var._parameters.reflections : "", 16384);
  else 
  _SX_var._parameters.reflections[0]='\0';
#line 299 "Test_SX.instr"
  _SX_var._parameters.geometry[0]='\0';
#line 299 "Test_SX.instr"
  _SX_var._parameters.mosaic_AB[0] = 0;
  _SX_var._parameters.mosaic_AB[1] = 0;
  _SX_var._parameters.mosaic_AB[2] = 0;
  _SX_var._parameters.mosaic_AB[3] = 0;
  _SX_var._parameters.mosaic_AB[4] = 0;
  _SX_var._parameters.mosaic_AB[5] = 0;
  _SX_var._parameters.mosaic_AB[6] = 0;
  _SX_var._parameters.mosaic_AB[7] = 0;
#line 80 "Test_SX.instr"
  _SX_var._parameters.xwidth = 0.01;
#line 80 "Test_SX.instr"
  _SX_var._parameters.yheight = 0.01;
#line 80 "Test_SX.instr"
  _SX_var._parameters.zdepth = 0.01;
#line 300 "Test_SX.instr"
  _SX_var._parameters.radius = 0;
#line 80 "Test_SX.instr"
  _SX_var._parameters.delta_d_d = 1e-4;
#line 80 "Test_SX.instr"
  _SX_var._parameters.mosaic = 10;
#line 301 "Test_SX.instr"
  _SX_var._parameters.mosaic_a = -1;
#line 301 "Test_SX.instr"
  _SX_var._parameters.mosaic_b = -1;
#line 301 "Test_SX.instr"
  _SX_var._parameters.mosaic_c = -1;
#line 302 "Test_SX.instr"
  _SX_var._parameters.recip_cell = 0;
#line 302 "Test_SX.instr"
  _SX_var._parameters.barns = 0;
#line 303 "Test_SX.instr"
  _SX_var._parameters.ax = 0;
#line 303 "Test_SX.instr"
  _SX_var._parameters.ay = 0;
#line 303 "Test_SX.instr"
  _SX_var._parameters.az = 0;
#line 304 "Test_SX.instr"
  _SX_var._parameters.bx = 0;
#line 304 "Test_SX.instr"
  _SX_var._parameters.by = 0;
#line 304 "Test_SX.instr"
  _SX_var._parameters.bz = 0;
#line 305 "Test_SX.instr"
  _SX_var._parameters.cx = 0;
#line 305 "Test_SX.instr"
  _SX_var._parameters.cy = 0;
#line 305 "Test_SX.instr"
  _SX_var._parameters.cz = 0;
#line 80 "Test_SX.instr"
  _SX_var._parameters.p_transmit = _instrument_var._parameters.trans;
#line 306 "Test_SX.instr"
  _SX_var._parameters.sigma_abs = 0;
#line 80 "Test_SX.instr"
  _SX_var._parameters.sigma_inc = _instrument_var._parameters.inc;
#line 307 "Test_SX.instr"
  _SX_var._parameters.aa = 0;
#line 307 "Test_SX.instr"
  _SX_var._parameters.bb = 0;
#line 307 "Test_SX.instr"
  _SX_var._parameters.cc = 0;
#line 80 "Test_SX.instr"
  _SX_var._parameters.order = _instrument_var._parameters.order;
#line 307 "Test_SX.instr"
  _SX_var._parameters.extra_order = 0;
#line 307 "Test_SX.instr"
  _SX_var._parameters.RX = 0;
#line 307 "Test_SX.instr"
  _SX_var._parameters.RY = 0;
#line 307 "Test_SX.instr"
  _SX_var._parameters.powder = 0;
#line 307 "Test_SX.instr"
  _SX_var._parameters.PG = 0;
#line 308 "Test_SX.instr"
  _SX_var._parameters.deltak = 1e-6;
#line 15453 "./Test_SX.c"


  /* component SX=Single_crystal() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
#line 82 "Test_SX.instr"
      (0)*DEG2RAD, (_instrument_var._parameters.omega)*DEG2RAD, (0)*DEG2RAD);
#line 15466 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _SX_var._rotation_absolute);
    rot_transpose(_PSD_var._rotation_absolute, tr1);
    rot_mul(_SX_var._rotation_absolute, tr1, _SX_var._rotation_relative);
    _SX_var._rotation_is_identity =  rot_test_identity(_SX_var._rotation_relative);
    tc1 = coords_set(
#line 81 "Test_SX.instr"
      0, 0, 0);
#line 15474 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _SX_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_PSD_var._position_absolute, _SX_var._position_absolute);
    _SX_var._position_relative = rot_apply(_SX_var._rotation_absolute, tc1);
  } /* SX=Single_crystal() AT ROTATED */
  DEBUG_COMPONENT("SX", _SX_var._position_absolute, _SX_var._rotation_absolute);
  instrument->_position_absolute[5] = _SX_var._position_absolute;
  instrument->_position_relative[5] = _SX_var._position_relative;
    _SX_var._position_relative_is_zero =  coords_test_zero(_SX_var._position_relative);
  instrument->counter_N[5]  = instrument->counter_P[5] = instrument->counter_P2[5] = 0;
  instrument->counter_AbsorbProp[5]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0004_SX", _SX_var._position_absolute, _SX_var._rotation_absolute, "Single_crystal");
        mccomp_param_nexus(nxhandle,"0004_SX", "reflections", 0, _instrument_var._parameters.reflections, "char*");
        mccomp_param_nexus(nxhandle,"0004_SX", "geometry", 0, 0, "char*");
        mccomp_param_nexus(nxhandle,"0004_SX", "mosaic_AB", "{ 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 }", "{ 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 }","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "xwidth", "0", "0.01","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "yheight", "0", "0.01","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "zdepth", "0", "0.01","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "radius", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "delta_d_d", "1e-4", "1e-4","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "mosaic", "-1", "10","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "mosaic_a", "-1", "-1","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "mosaic_b", "-1", "-1","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "mosaic_c", "-1", "-1","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "recip_cell", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "barns", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "ax", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "ay", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "az", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "bx", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "by", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "bz", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "cx", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "cy", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "cz", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "p_transmit", "0.001", "_instrument_var._parameters.trans","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "sigma_abs", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "sigma_inc", "0", "_instrument_var._parameters.inc","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "aa", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "bb", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "cc", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "order", "0", "_instrument_var._parameters.order","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "extra_order", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "RX", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "RY", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "powder", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "PG", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0004_SX", "deltak", "1e-6", "1e-6","MCNUM");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _SX_setpos */

/* component Full_mon=PSD_monitor_4PI() SETTING, POSITION/ROTATION */
int _Full_mon_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Full_mon_setpos] component Full_mon=PSD_monitor_4PI() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:63]");
  stracpy(_Full_mon_var._name, "Full_mon", 16384);
  stracpy(_Full_mon_var._type, "PSD_monitor_4PI", 16384);
  _Full_mon_var._index=6;
  int current_setpos_index = 6;
#line 90 "Test_SX.instr"
  _Full_mon_var._parameters.nx = 100;
#line 90 "Test_SX.instr"
  _Full_mon_var._parameters.ny = 100;
#line 90 "Test_SX.instr"
  if("FULL" && strlen("FULL"))
    stracpy(_Full_mon_var._parameters.filename, "FULL" ? "FULL" : "", 16384);
  else 
  _Full_mon_var._parameters.filename[0]='\0';
#line 50 "Test_SX.instr"
  _Full_mon_var._parameters.nowritefile = 0;
#line 90 "Test_SX.instr"
  _Full_mon_var._parameters.radius = 1;
#line 90 "Test_SX.instr"
  _Full_mon_var._parameters.restore_neutron = 1;
#line 15560 "./Test_SX.c"


  /* component Full_mon=PSD_monitor_4PI() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15572 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _Full_mon_var._rotation_absolute);
    rot_transpose(_SX_var._rotation_absolute, tr1);
    rot_mul(_Full_mon_var._rotation_absolute, tr1, _Full_mon_var._rotation_relative);
    _Full_mon_var._rotation_is_identity =  rot_test_identity(_Full_mon_var._rotation_relative);
    tc1 = coords_set(
#line 91 "Test_SX.instr"
      0, 0, 0);
#line 15580 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _Full_mon_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_SX_var._position_absolute, _Full_mon_var._position_absolute);
    _Full_mon_var._position_relative = rot_apply(_Full_mon_var._rotation_absolute, tc1);
  } /* Full_mon=PSD_monitor_4PI() AT ROTATED */
  DEBUG_COMPONENT("Full_mon", _Full_mon_var._position_absolute, _Full_mon_var._rotation_absolute);
  instrument->_position_absolute[6] = _Full_mon_var._position_absolute;
  instrument->_position_relative[6] = _Full_mon_var._position_relative;
    _Full_mon_var._position_relative_is_zero =  coords_test_zero(_Full_mon_var._position_relative);
  instrument->counter_N[6]  = instrument->counter_P[6] = instrument->counter_P2[6] = 0;
  instrument->counter_AbsorbProp[6]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0005_Full_mon", _Full_mon_var._position_absolute, _Full_mon_var._rotation_absolute, "PSD_monitor_4PI");
        mccomp_param_nexus(nxhandle,"0005_Full_mon", "nx", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0005_Full_mon", "ny", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0005_Full_mon", "filename", 0, "FULL", "char*");
        mccomp_param_nexus(nxhandle,"0005_Full_mon", "nowritefile", "0", "0","int");
        mccomp_param_nexus(nxhandle,"0005_Full_mon", "radius", "1", "1","MCNUM");
        mccomp_param_nexus(nxhandle,"0005_Full_mon", "restore_neutron", "0", "1","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Full_mon_setpos */

/* component Sph_tun=PSD_monitor_4PI() SETTING, POSITION/ROTATION */
int _Sph_tun_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Sph_tun_setpos] component Sph_tun=PSD_monitor_4PI() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:63]");
  stracpy(_Sph_tun_var._name, "Sph_tun", 16384);
  stracpy(_Sph_tun_var._type, "PSD_monitor_4PI", 16384);
  _Sph_tun_var._index=7;
  int current_setpos_index = 7;
#line 93 "Test_SX.instr"
  _Sph_tun_var._parameters.nx = 100;
#line 93 "Test_SX.instr"
  _Sph_tun_var._parameters.ny = 100;
#line 93 "Test_SX.instr"
  if("tun" && strlen("tun"))
    stracpy(_Sph_tun_var._parameters.filename, "tun" ? "tun" : "", 16384);
  else 
  _Sph_tun_var._parameters.filename[0]='\0';
#line 50 "Test_SX.instr"
  _Sph_tun_var._parameters.nowritefile = 0;
#line 93 "Test_SX.instr"
  _Sph_tun_var._parameters.radius = 1;
#line 93 "Test_SX.instr"
  _Sph_tun_var._parameters.restore_neutron = 1;
#line 15636 "./Test_SX.c"


  /* component Sph_tun=PSD_monitor_4PI() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15648 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _Sph_tun_var._rotation_absolute);
    rot_transpose(_Full_mon_var._rotation_absolute, tr1);
    rot_mul(_Sph_tun_var._rotation_absolute, tr1, _Sph_tun_var._rotation_relative);
    _Sph_tun_var._rotation_is_identity =  rot_test_identity(_Sph_tun_var._rotation_relative);
    tc1 = coords_set(
#line 94 "Test_SX.instr"
      0, 0, 0);
#line 15656 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _Sph_tun_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_Full_mon_var._position_absolute, _Sph_tun_var._position_absolute);
    _Sph_tun_var._position_relative = rot_apply(_Sph_tun_var._rotation_absolute, tc1);
  } /* Sph_tun=PSD_monitor_4PI() AT ROTATED */
  DEBUG_COMPONENT("Sph_tun", _Sph_tun_var._position_absolute, _Sph_tun_var._rotation_absolute);
  instrument->_position_absolute[7] = _Sph_tun_var._position_absolute;
  instrument->_position_relative[7] = _Sph_tun_var._position_relative;
    _Sph_tun_var._position_relative_is_zero =  coords_test_zero(_Sph_tun_var._position_relative);
  instrument->counter_N[7]  = instrument->counter_P[7] = instrument->counter_P2[7] = 0;
  instrument->counter_AbsorbProp[7]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0006_Sph_tun", _Sph_tun_var._position_absolute, _Sph_tun_var._rotation_absolute, "PSD_monitor_4PI");
        mccomp_param_nexus(nxhandle,"0006_Sph_tun", "nx", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0006_Sph_tun", "ny", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0006_Sph_tun", "filename", 0, "tun", "char*");
        mccomp_param_nexus(nxhandle,"0006_Sph_tun", "nowritefile", "0", "0","int");
        mccomp_param_nexus(nxhandle,"0006_Sph_tun", "radius", "1", "1","MCNUM");
        mccomp_param_nexus(nxhandle,"0006_Sph_tun", "restore_neutron", "0", "1","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Sph_tun_setpos */

/* component PSDBS=PSD_monitor() SETTING, POSITION/ROTATION */
int _PSDBS_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_PSDBS_setpos] component PSDBS=PSD_monitor() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:62]");
  stracpy(_PSDBS_var._name, "PSDBS", 16384);
  stracpy(_PSDBS_var._type, "PSD_monitor", 16384);
  _PSDBS_var._index=8;
  int current_setpos_index = 8;
#line 48 "Test_SX.instr"
  _PSDBS_var._parameters.nx = 90;
#line 48 "Test_SX.instr"
  _PSDBS_var._parameters.ny = 90;
#line 96 "Test_SX.instr"
  if("BS0" && strlen("BS0"))
    stracpy(_PSDBS_var._parameters.filename, "BS0" ? "BS0" : "", 16384);
  else 
  _PSDBS_var._parameters.filename[0]='\0';
#line 49 "Test_SX.instr"
  _PSDBS_var._parameters.xmin = -0.05;
#line 49 "Test_SX.instr"
  _PSDBS_var._parameters.xmax = 0.05;
#line 49 "Test_SX.instr"
  _PSDBS_var._parameters.ymin = -0.05;
#line 49 "Test_SX.instr"
  _PSDBS_var._parameters.ymax = 0.05;
#line 96 "Test_SX.instr"
  _PSDBS_var._parameters.xwidth = 0.04;
#line 96 "Test_SX.instr"
  _PSDBS_var._parameters.yheight = 0.04;
#line 96 "Test_SX.instr"
  _PSDBS_var._parameters.restore_neutron = 1;
#line 50 "Test_SX.instr"
  _PSDBS_var._parameters.nowritefile = 0;
#line 15722 "./Test_SX.c"


  /* component PSDBS=PSD_monitor() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15734 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _PSDBS_var._rotation_absolute);
    rot_transpose(_Sph_tun_var._rotation_absolute, tr1);
    rot_mul(_PSDBS_var._rotation_absolute, tr1, _PSDBS_var._rotation_relative);
    _PSDBS_var._rotation_is_identity =  rot_test_identity(_PSDBS_var._rotation_relative);
    tc1 = coords_set(
#line 97 "Test_SX.instr"
      0, 0, 0.5);
#line 15742 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _PSDBS_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_Sph_tun_var._position_absolute, _PSDBS_var._position_absolute);
    _PSDBS_var._position_relative = rot_apply(_PSDBS_var._rotation_absolute, tc1);
  } /* PSDBS=PSD_monitor() AT ROTATED */
  DEBUG_COMPONENT("PSDBS", _PSDBS_var._position_absolute, _PSDBS_var._rotation_absolute);
  instrument->_position_absolute[8] = _PSDBS_var._position_absolute;
  instrument->_position_relative[8] = _PSDBS_var._position_relative;
    _PSDBS_var._position_relative_is_zero =  coords_test_zero(_PSDBS_var._position_relative);
  instrument->counter_N[8]  = instrument->counter_P[8] = instrument->counter_P2[8] = 0;
  instrument->counter_AbsorbProp[8]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0007_PSDBS", _PSDBS_var._position_absolute, _PSDBS_var._rotation_absolute, "PSD_monitor");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "nx", "90", "90","int");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "ny", "90", "90","int");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "filename", 0, "BS0", "char*");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "xmin", "-0.05", "-0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "xmax", "0.05", "0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "ymin", "-0.05", "-0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "ymax", "0.05", "0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "xwidth", "0", "0.04","MCNUM");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "yheight", "0", "0.04","MCNUM");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "restore_neutron", "0", "1","int");
        mccomp_param_nexus(nxhandle,"0007_PSDBS", "nowritefile", "0", "0","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _PSDBS_setpos */

/* component BeamStop=Beamstop() SETTING, POSITION/ROTATION */
int _BeamStop_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_BeamStop_setpos] component BeamStop=Beamstop() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp:50]");
  stracpy(_BeamStop_var._name, "BeamStop", 16384);
  stracpy(_BeamStop_var._type, "Beamstop", 16384);
  _BeamStop_var._index=9;
  int current_setpos_index = 9;
#line 44 "Test_SX.instr"
  _BeamStop_var._parameters.xmin = -0.05;
#line 44 "Test_SX.instr"
  _BeamStop_var._parameters.xmax = 0.05;
#line 44 "Test_SX.instr"
  _BeamStop_var._parameters.ymin = -0.05;
#line 44 "Test_SX.instr"
  _BeamStop_var._parameters.ymax = 0.05;
#line 45 "Test_SX.instr"
  _BeamStop_var._parameters.xwidth = 0;
#line 45 "Test_SX.instr"
  _BeamStop_var._parameters.yheight = 0;
#line 99 "Test_SX.instr"
  _BeamStop_var._parameters.radius = 0.1;
#line 15802 "./Test_SX.c"

  /* component BeamStop=Beamstop() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15813 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _BeamStop_var._rotation_absolute);
    rot_transpose(_PSDBS_var._rotation_absolute, tr1);
    rot_mul(_BeamStop_var._rotation_absolute, tr1, _BeamStop_var._rotation_relative);
    _BeamStop_var._rotation_is_identity =  rot_test_identity(_BeamStop_var._rotation_relative);
    tc1 = coords_set(
#line 100 "Test_SX.instr"
      0, 0, 0.5);
#line 15821 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _BeamStop_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_PSDBS_var._position_absolute, _BeamStop_var._position_absolute);
    _BeamStop_var._position_relative = rot_apply(_BeamStop_var._rotation_absolute, tc1);
  } /* BeamStop=Beamstop() AT ROTATED */
  DEBUG_COMPONENT("BeamStop", _BeamStop_var._position_absolute, _BeamStop_var._rotation_absolute);
  instrument->_position_absolute[9] = _BeamStop_var._position_absolute;
  instrument->_position_relative[9] = _BeamStop_var._position_relative;
    _BeamStop_var._position_relative_is_zero =  coords_test_zero(_BeamStop_var._position_relative);
  instrument->counter_N[9]  = instrument->counter_P[9] = instrument->counter_P2[9] = 0;
  instrument->counter_AbsorbProp[9]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0008_BeamStop", _BeamStop_var._position_absolute, _BeamStop_var._rotation_absolute, "Beamstop");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "xmin", "-0.05", "-0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "xmax", "0.05", "0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "ymin", "-0.05", "-0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "ymax", "0.05", "0.05","MCNUM");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "xwidth", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "yheight", "0", "0","MCNUM");
        mccomp_param_nexus(nxhandle,"0008_BeamStop", "radius", "0", "0.1","MCNUM");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _BeamStop_setpos */

/* component Sph_mon=PSD_monitor_4PI() SETTING, POSITION/ROTATION */
int _Sph_mon_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Sph_mon_setpos] component Sph_mon=PSD_monitor_4PI() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:63]");
  stracpy(_Sph_mon_var._name, "Sph_mon", 16384);
  stracpy(_Sph_mon_var._type, "PSD_monitor_4PI", 16384);
  _Sph_mon_var._index=10;
  int current_setpos_index = 10;
#line 102 "Test_SX.instr"
  _Sph_mon_var._parameters.nx = 100;
#line 102 "Test_SX.instr"
  _Sph_mon_var._parameters.ny = 100;
#line 102 "Test_SX.instr"
  if("Tot" && strlen("Tot"))
    stracpy(_Sph_mon_var._parameters.filename, "Tot" ? "Tot" : "", 16384);
  else 
  _Sph_mon_var._parameters.filename[0]='\0';
#line 50 "Test_SX.instr"
  _Sph_mon_var._parameters.nowritefile = 0;
#line 102 "Test_SX.instr"
  _Sph_mon_var._parameters.radius = 1;
#line 102 "Test_SX.instr"
  _Sph_mon_var._parameters.restore_neutron = 1;
#line 15878 "./Test_SX.c"


  /* component Sph_mon=PSD_monitor_4PI() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15890 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _Sph_mon_var._rotation_absolute);
    rot_transpose(_BeamStop_var._rotation_absolute, tr1);
    rot_mul(_Sph_mon_var._rotation_absolute, tr1, _Sph_mon_var._rotation_relative);
    _Sph_mon_var._rotation_is_identity =  rot_test_identity(_Sph_mon_var._rotation_relative);
    tc1 = coords_set(
#line 103 "Test_SX.instr"
      0, 0, 0);
#line 15898 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _Sph_mon_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_BeamStop_var._position_absolute, _Sph_mon_var._position_absolute);
    _Sph_mon_var._position_relative = rot_apply(_Sph_mon_var._rotation_absolute, tc1);
  } /* Sph_mon=PSD_monitor_4PI() AT ROTATED */
  DEBUG_COMPONENT("Sph_mon", _Sph_mon_var._position_absolute, _Sph_mon_var._rotation_absolute);
  instrument->_position_absolute[10] = _Sph_mon_var._position_absolute;
  instrument->_position_relative[10] = _Sph_mon_var._position_relative;
    _Sph_mon_var._position_relative_is_zero =  coords_test_zero(_Sph_mon_var._position_relative);
  instrument->counter_N[10]  = instrument->counter_P[10] = instrument->counter_P2[10] = 0;
  instrument->counter_AbsorbProp[10]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0009_Sph_mon", _Sph_mon_var._position_absolute, _Sph_mon_var._rotation_absolute, "PSD_monitor_4PI");
        mccomp_param_nexus(nxhandle,"0009_Sph_mon", "nx", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0009_Sph_mon", "ny", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0009_Sph_mon", "filename", 0, "Tot", "char*");
        mccomp_param_nexus(nxhandle,"0009_Sph_mon", "nowritefile", "0", "0","int");
        mccomp_param_nexus(nxhandle,"0009_Sph_mon", "radius", "1", "1","MCNUM");
        mccomp_param_nexus(nxhandle,"0009_Sph_mon", "restore_neutron", "0", "1","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Sph_mon_setpos */

/* component Sph_coh=PSD_monitor_4PI() SETTING, POSITION/ROTATION */
int _Sph_coh_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Sph_coh_setpos] component Sph_coh=PSD_monitor_4PI() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:63]");
  stracpy(_Sph_coh_var._name, "Sph_coh", 16384);
  stracpy(_Sph_coh_var._type, "PSD_monitor_4PI", 16384);
  _Sph_coh_var._index=11;
  int current_setpos_index = 11;
#line 105 "Test_SX.instr"
  _Sph_coh_var._parameters.nx = 100;
#line 105 "Test_SX.instr"
  _Sph_coh_var._parameters.ny = 100;
#line 105 "Test_SX.instr"
  if("coh" && strlen("coh"))
    stracpy(_Sph_coh_var._parameters.filename, "coh" ? "coh" : "", 16384);
  else 
  _Sph_coh_var._parameters.filename[0]='\0';
#line 50 "Test_SX.instr"
  _Sph_coh_var._parameters.nowritefile = 0;
#line 105 "Test_SX.instr"
  _Sph_coh_var._parameters.radius = 1;
#line 105 "Test_SX.instr"
  _Sph_coh_var._parameters.restore_neutron = 1;
#line 15954 "./Test_SX.c"


  /* component Sph_coh=PSD_monitor_4PI() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 15966 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _Sph_coh_var._rotation_absolute);
    rot_transpose(_Sph_mon_var._rotation_absolute, tr1);
    rot_mul(_Sph_coh_var._rotation_absolute, tr1, _Sph_coh_var._rotation_relative);
    _Sph_coh_var._rotation_is_identity =  rot_test_identity(_Sph_coh_var._rotation_relative);
    tc1 = coords_set(
#line 106 "Test_SX.instr"
      0, 0, 0);
#line 15974 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _Sph_coh_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_Sph_mon_var._position_absolute, _Sph_coh_var._position_absolute);
    _Sph_coh_var._position_relative = rot_apply(_Sph_coh_var._rotation_absolute, tc1);
  } /* Sph_coh=PSD_monitor_4PI() AT ROTATED */
  DEBUG_COMPONENT("Sph_coh", _Sph_coh_var._position_absolute, _Sph_coh_var._rotation_absolute);
  instrument->_position_absolute[11] = _Sph_coh_var._position_absolute;
  instrument->_position_relative[11] = _Sph_coh_var._position_relative;
    _Sph_coh_var._position_relative_is_zero =  coords_test_zero(_Sph_coh_var._position_relative);
  instrument->counter_N[11]  = instrument->counter_P[11] = instrument->counter_P2[11] = 0;
  instrument->counter_AbsorbProp[11]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0010_Sph_coh", _Sph_coh_var._position_absolute, _Sph_coh_var._rotation_absolute, "PSD_monitor_4PI");
        mccomp_param_nexus(nxhandle,"0010_Sph_coh", "nx", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0010_Sph_coh", "ny", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0010_Sph_coh", "filename", 0, "coh", "char*");
        mccomp_param_nexus(nxhandle,"0010_Sph_coh", "nowritefile", "0", "0","int");
        mccomp_param_nexus(nxhandle,"0010_Sph_coh", "radius", "1", "1","MCNUM");
        mccomp_param_nexus(nxhandle,"0010_Sph_coh", "restore_neutron", "0", "1","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Sph_coh_setpos */

/* component Sph_inc=PSD_monitor_4PI() SETTING, POSITION/ROTATION */
int _Sph_inc_setpos(void)
{ /* sets initial component parameters, position and rotation */
  SIG_MESSAGE("[_Sph_inc_setpos] component Sph_inc=PSD_monitor_4PI() SETTING [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:63]");
  stracpy(_Sph_inc_var._name, "Sph_inc", 16384);
  stracpy(_Sph_inc_var._type, "PSD_monitor_4PI", 16384);
  _Sph_inc_var._index=12;
  int current_setpos_index = 12;
#line 108 "Test_SX.instr"
  _Sph_inc_var._parameters.nx = 100;
#line 108 "Test_SX.instr"
  _Sph_inc_var._parameters.ny = 100;
#line 108 "Test_SX.instr"
  if("inc" && strlen("inc"))
    stracpy(_Sph_inc_var._parameters.filename, "inc" ? "inc" : "", 16384);
  else 
  _Sph_inc_var._parameters.filename[0]='\0';
#line 50 "Test_SX.instr"
  _Sph_inc_var._parameters.nowritefile = 0;
#line 108 "Test_SX.instr"
  _Sph_inc_var._parameters.radius = 1;
#line 108 "Test_SX.instr"
  _Sph_inc_var._parameters.restore_neutron = 1;
#line 16030 "./Test_SX.c"


  /* component Sph_inc=PSD_monitor_4PI() AT ROTATED */
  {
    Coords tc1, tc2;
    tc1 = coords_set(0,0,0);
    tc2 = coords_set(0,0,0);
    Rotation tr1;
    rot_set_rotation(tr1,0,0,0);
    rot_set_rotation(tr1,
      (0.0)*DEG2RAD, (0.0)*DEG2RAD, (0.0)*DEG2RAD);
#line 16042 "./Test_SX.c"
    rot_mul(tr1, _sample_cradle_var._rotation_absolute, _Sph_inc_var._rotation_absolute);
    rot_transpose(_Sph_coh_var._rotation_absolute, tr1);
    rot_mul(_Sph_inc_var._rotation_absolute, tr1, _Sph_inc_var._rotation_relative);
    _Sph_inc_var._rotation_is_identity =  rot_test_identity(_Sph_inc_var._rotation_relative);
    tc1 = coords_set(
#line 109 "Test_SX.instr"
      0, 0, 0);
#line 16050 "./Test_SX.c"
    rot_transpose(_sample_cradle_var._rotation_absolute, tr1);
    tc2 = rot_apply(tr1, tc1);
    _Sph_inc_var._position_absolute = coords_add(_sample_cradle_var._position_absolute, tc2);
    tc1 = coords_sub(_Sph_coh_var._position_absolute, _Sph_inc_var._position_absolute);
    _Sph_inc_var._position_relative = rot_apply(_Sph_inc_var._rotation_absolute, tc1);
  } /* Sph_inc=PSD_monitor_4PI() AT ROTATED */
  DEBUG_COMPONENT("Sph_inc", _Sph_inc_var._position_absolute, _Sph_inc_var._rotation_absolute);
  instrument->_position_absolute[12] = _Sph_inc_var._position_absolute;
  instrument->_position_relative[12] = _Sph_inc_var._position_relative;
    _Sph_inc_var._position_relative_is_zero =  coords_test_zero(_Sph_inc_var._position_relative);
  instrument->counter_N[12]  = instrument->counter_P[12] = instrument->counter_P2[12] = 0;
  instrument->counter_AbsorbProp[12]= 0;
  #ifdef USE_NEXUS
  if(nxhandle) {
    if ((!mcdotrace) && mcformat && strcasestr(mcformat, "NeXus")) {
    MPI_MASTER(
        mccomp_placement_type_nexus(nxhandle,"0011_Sph_inc", _Sph_inc_var._position_absolute, _Sph_inc_var._rotation_absolute, "PSD_monitor_4PI");
        mccomp_param_nexus(nxhandle,"0011_Sph_inc", "nx", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0011_Sph_inc", "ny", "90", "100","int");
        mccomp_param_nexus(nxhandle,"0011_Sph_inc", "filename", 0, "inc", "char*");
        mccomp_param_nexus(nxhandle,"0011_Sph_inc", "nowritefile", "0", "0","int");
        mccomp_param_nexus(nxhandle,"0011_Sph_inc", "radius", "1", "1","MCNUM");
        mccomp_param_nexus(nxhandle,"0011_Sph_inc", "restore_neutron", "0", "1","int");
      );
    }
  } else {
    // fprintf(stderr,"NO NEXUS FILE");
  }
  #endif
  return(0);
} /* _Sph_inc_setpos */

_class_Progress_bar *class_Progress_bar_init(_class_Progress_bar *_comp
) {
  #define profile (_comp->_parameters.profile)
  #define percent (_comp->_parameters.percent)
  #define flag_save (_comp->_parameters.flag_save)
  #define minutes (_comp->_parameters.minutes)
  #define IntermediateCnts (_comp->_parameters.IntermediateCnts)
  #define StartTime (_comp->_parameters.StartTime)
  #define EndTime (_comp->_parameters.EndTime)
  #define CurrentTime (_comp->_parameters.CurrentTime)
  #define infostring (_comp->_parameters.infostring)
  SIG_MESSAGE("[_Origin_init] component Origin=Progress_bar() INITIALISE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp:58]");

#line 59 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp"
  IntermediateCnts = 0;
  StartTime = 0;
  EndTime = 0;
  CurrentTime = 0;

  fprintf (stdout, "[%s] Initialize\n", instrument_name);
  if (percent * mcget_ncount () / 100 < 1e5) {
    percent = 1e5 * 100.0 / mcget_ncount ();
  }
  #ifdef OPENACC
  time (&StartTime);
  #endif

  #ifdef USE_MPI
  sprintf (infostring, "(%i MPI processes) ", mpi_node_count);
  #else
  sprintf (infostring, "(single process) ");
  #endif
#line 16115 "./Test_SX.c"
  #undef profile
  #undef percent
  #undef flag_save
  #undef minutes
  #undef IntermediateCnts
  #undef StartTime
  #undef EndTime
  #undef CurrentTime
  #undef infostring
  return(_comp);
} /* class_Progress_bar_init */

_class_Source_gen *class_Source_gen_init(_class_Source_gen *_comp
) {
  #define flux_file (_comp->_parameters.flux_file)
  #define xdiv_file (_comp->_parameters.xdiv_file)
  #define ydiv_file (_comp->_parameters.ydiv_file)
  #define radius (_comp->_parameters.radius)
  #define dist (_comp->_parameters.dist)
  #define focus_xw (_comp->_parameters.focus_xw)
  #define focus_yh (_comp->_parameters.focus_yh)
  #define focus_aw (_comp->_parameters.focus_aw)
  #define focus_ah (_comp->_parameters.focus_ah)
  #define E0 (_comp->_parameters.E0)
  #define dE (_comp->_parameters.dE)
  #define lambda0 (_comp->_parameters.lambda0)
  #define dlambda (_comp->_parameters.dlambda)
  #define I1 (_comp->_parameters.I1)
  #define yheight (_comp->_parameters.yheight)
  #define xwidth (_comp->_parameters.xwidth)
  #define verbose (_comp->_parameters.verbose)
  #define T1 (_comp->_parameters.T1)
  #define flux_file_perAA (_comp->_parameters.flux_file_perAA)
  #define flux_file_log (_comp->_parameters.flux_file_log)
  #define Lmin (_comp->_parameters.Lmin)
  #define Lmax (_comp->_parameters.Lmax)
  #define Emin (_comp->_parameters.Emin)
  #define Emax (_comp->_parameters.Emax)
  #define T2 (_comp->_parameters.T2)
  #define I2 (_comp->_parameters.I2)
  #define T3 (_comp->_parameters.T3)
  #define I3 (_comp->_parameters.I3)
  #define zdepth (_comp->_parameters.zdepth)
  #define target_index (_comp->_parameters.target_index)
  #define p_in (_comp->_parameters.p_in)
  #define lambda1 (_comp->_parameters.lambda1)
  #define lambda2 (_comp->_parameters.lambda2)
  #define lambda3 (_comp->_parameters.lambda3)
  #define pTable (_comp->_parameters.pTable)
  #define pTable_x (_comp->_parameters.pTable_x)
  #define pTable_y (_comp->_parameters.pTable_y)
  #define pTable_xmin (_comp->_parameters.pTable_xmin)
  #define pTable_xmax (_comp->_parameters.pTable_xmax)
  #define pTable_xsum (_comp->_parameters.pTable_xsum)
  #define pTable_ymin (_comp->_parameters.pTable_ymin)
  #define pTable_ymax (_comp->_parameters.pTable_ymax)
  #define pTable_ysum (_comp->_parameters.pTable_ysum)
  #define pTable_dxmin (_comp->_parameters.pTable_dxmin)
  #define pTable_dxmax (_comp->_parameters.pTable_dxmax)
  #define pTable_dymin (_comp->_parameters.pTable_dymin)
  #define pTable_dymax (_comp->_parameters.pTable_dymax)
  SIG_MESSAGE("[_Source_init] component Source=Source_gen() INITIALISE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp:204]");

#line 205 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp"
  pTable_xsum = 0;
  pTable_ysum = 0;

  double source_area, k;

  if (target_index && !dist) {
    Coords ToTarget;
    double tx, ty, tz;
    ToTarget = coords_sub (POS_A_COMP_INDEX (INDEX_CURRENT_COMP + target_index), POS_A_CURRENT_COMP);
    ToTarget = rot_apply (ROT_A_CURRENT_COMP, ToTarget);
    coords_get (ToTarget, &tx, &ty, &tz);
    dist = sqrt (tx * tx + ty * ty + tz * tz);
  }

  /* spectrum characteristics */
  if (flux_file && strlen (flux_file) && strcmp (flux_file, "NULL") && strcmp (flux_file, "0")) {
    if (Table_Read (&pTable, flux_file, 1) <= 0) /* read 1st block data from file into pTable */
      exit (fprintf (stderr, "Source_gen: %s: can not read flux file %s\n", NAME_CURRENT_COMP, flux_file));
    /* put table in Log scale */
    int i;
    if (pTable.columns < 2)
      exit (fprintf (stderr, "Source_gen: %s: Flux file %s should contain at least 2 columns [wavelength in Angs,flux].\n", NAME_CURRENT_COMP, flux_file));
    double table_lmin = FLT_MAX, table_lmax = -FLT_MAX;
    double tmin = FLT_MAX, tmax = -FLT_MAX;
    for (i = 0; i < pTable.rows; i++) {
      double val = Table_Index (pTable, i, 1);
      val = Table_Index (pTable, i, 0); /* lambda */
      if (val > tmax)
        tmax = val;
      if (val < tmin)
        tmin = val;
    }
    for (i = 0; i < pTable.rows; i++) {
      double val = Table_Index (pTable, i, 1);
      if (val < 0)
        fprintf (stderr, "Source_gen: %s: File %s has negative flux at row %i.\n", NAME_CURRENT_COMP, flux_file, i + 1);
      if (flux_file_log)
        val = log (val > 0 ? val : tmin / 10);
      Table_SetElement (&pTable, i, 1, val);
      val = Table_Index (pTable, i, 0); /* lambda */
      if (val > table_lmax)
        table_lmax = val;
      if (val < table_lmin)
        table_lmin = val;
    }
    if (!Lmin && !Lmax && !lambda0 && !dlambda && !E0 && !dE && !Emin && !Emax) {
      Lmin = table_lmin;
      Lmax = table_lmax;
    }
    if (Lmax > table_lmax) {
      if (verbose)
        fprintf (stderr, "Source_gen: %s: Maximum wavelength %g is beyond table range upper limit %g. Constraining.\n", NAME_CURRENT_COMP, Lmax, table_lmax);
      Lmax = table_lmax;
    }
    if (Lmin < table_lmin) {
      if (verbose)
        fprintf (stderr, "Source_gen: %s: Minimum wavelength %g is below table range lower limit %g. Constraining.\n", NAME_CURRENT_COMP, Lmin, table_lmin);
      Lmin = table_lmin;
    }
  } /* end flux file */
  else {
    k = 1.38066e-23; /* k_B */
    if (T1 > 0) {
      lambda1 = 1.0e10 * sqrt (HBAR * HBAR * 4.0 * PI * PI / 2.0 / MNEUTRON / k / T1);
    } else {
      lambda1 = lambda0;
    }

    if (T2 > 0) {
      lambda2 = 1.0e10 * sqrt (HBAR * HBAR * 4.0 * PI * PI / 2.0 / MNEUTRON / k / T2);
    } else {
      lambda2 = lambda0;
    }

    if (T3 > 0) {
      lambda3 = 1.0e10 * sqrt (HBAR * HBAR * 4.0 * PI * PI / 2.0 / MNEUTRON / k / T3);
    } else {
      lambda3 = lambda0;
    }
  }

  /* now read position-divergence files, if any */
  if (xdiv_file && strlen (xdiv_file) && strcmp (xdiv_file, "NULL") && strcmp (xdiv_file, "0")) {
    int i, j;
    if (Table_Read (&pTable_x, xdiv_file, 1) <= 0) /* read 1st block data from file into pTable */
      exit (fprintf (stderr, "Source_gen: %s: can not read XDiv file %s\n", NAME_CURRENT_COMP, xdiv_file));
    pTable_xsum = 0;
    for (i = 0; i < pTable_x.rows; i++)
      for (j = 0; j < pTable_x.columns; j++)
        pTable_xsum += Table_Index (pTable_x, i, j);

    /* now extract limits */
    char** parsing;
    char xylimits[1024];
    strcpy (xylimits, "");
    parsing = Table_ParseHeader (pTable_x.header, "xlimits", "xylimits", NULL);

    if (parsing) {
      if (parsing[0])
        strcpy (xylimits, str_dup_numeric (parsing[0]));
      if (parsing[1] && !strlen (xylimits))
        strcpy (xylimits, str_dup_numeric (parsing[1]));
      for (i = 0; i <= 1; i++) {
        if (parsing[i])
          free (parsing[i]);
      }
      free (parsing);
    }
    i = sscanf (xylimits, "%lg %lg %lg %lg", &(pTable_xmin), &(pTable_xmax), &(pTable_dxmin), &(pTable_dxmax));
    if (i != 2 && i != 4 && verbose)
      fprintf (stderr, "Source_gen: %s: invalid xylimits '%s' from file %s. extracted %i values\n", NAME_CURRENT_COMP, xylimits, xdiv_file, i);

    if (!xwidth)
      xwidth = pTable_xmax - pTable_xmin;
    if (!focus_xw && !dist)
      focus_xw = fabs (pTable_dxmax - pTable_dxmin);
  } /* end xdiv file */

  if (ydiv_file && strlen (ydiv_file) && strcmp (ydiv_file, "NULL") && strcmp (ydiv_file, "0")) {
    int i, j;
    if (Table_Read (&pTable_y, ydiv_file, 1) <= 0) /* read 1st block data from file into pTable */
      exit (fprintf (stderr, "Source_gen: %s: can not read YDiv file %s\n", NAME_CURRENT_COMP, ydiv_file));
    pTable_ysum = 0;
    for (i = 0; i < pTable_y.rows; i++)
      for (j = 0; j < pTable_y.columns; j++)
        pTable_ysum += Table_Index (pTable_y, i, j);

    /* now extract limits */
    char** parsing;
    char xylimits[1024];
    strcpy (xylimits, "");
    parsing = Table_ParseHeader (pTable_y.header, "xlimits", "xylimits", NULL);

    if (parsing) {
      if (parsing[0])
        strcpy (xylimits, str_dup_numeric (parsing[0]));
      if (parsing[1] && !strlen (xylimits))
        strcpy (xylimits, str_dup_numeric (parsing[1]));
      for (i = 0; i <= 1; i++) {
        if (parsing[i])
          free (parsing[i]);
      }
      free (parsing);
    }
    i = sscanf (xylimits, "%lg %lg %lg %lg", &(pTable_ymin), &(pTable_ymax), &(pTable_dymin), &(pTable_dymax));
    if (i != 2 && i != 4 && verbose)
      fprintf (stderr, "Source_gen: %s: invalid xylimits '%s' from file %s. extracted %i values\n", NAME_CURRENT_COMP, xylimits, ydiv_file, i);
    if (!yheight)
      yheight = pTable_ymax - pTable_ymin;
    if (!focus_yh && !dist)
      focus_yh = fabs (pTable_dymax - pTable_dymin);
  } /* end ydiv file */

  /* tests for parameter values */
  if (Emin < 0 || Emax < 0 || Lmin < 0 || Lmax < 0 || E0 < 0 || dE < 0 || lambda0 < 0 || dlambda < 0) {
    fprintf (stderr,
             "Source_gen: %s: Error: Negative average\n"
             "            or range values for wavelength or energy encountered\n",
             NAME_CURRENT_COMP);
    exit (-1);
  }
  if ((Emin == 0 && Emax > 0) || (dE > 0 && dE >= E0)) {
    fprintf (stderr, "Source_gen: %s: Error: minimal energy cannot be less or equal zero\n", NAME_CURRENT_COMP);
    exit (-1);
  }
  if ((Emax >= Emin) && (Emin > 0)) {
    E0 = (Emax + Emin) / 2;
    dE = (Emax - Emin) / 2;
  }
  if ((E0 > dE) && (dE >= 0)) {
    Lmin = sqrt (81.81 / (E0 + dE)); /* Angstroem */
    Lmax = sqrt (81.81 / (E0 - dE));
  }
  if (Lmax > 0) {
    lambda0 = (Lmax + Lmin) / 2;
    dlambda = (Lmax - Lmin) / 2;
  }
  if (lambda0 <= 0 || (lambda0 < dlambda) || (dlambda < 0)) {
    fprintf (stderr, "Source_gen: %s: Error: Wavelength range %.3f +/- %.3f AA calculated \n", NAME_CURRENT_COMP, lambda0, dlambda);
    fprintf (stderr, "- whole wavelength range must be >= 0 \n");
    fprintf (stderr, "- range must be > 0; otherwise intensity gets zero, use other sources in this case \n\n");
    exit (-1);
  }

  radius = fabs (radius);
  xwidth = fabs (xwidth);
  yheight = fabs (yheight);
  I1 = fabs (I1);
  lambda0 = fabs (lambda0);
  dlambda = fabs (dlambda);
  focus_xw = fabs (focus_xw);
  focus_yh = fabs (focus_yh);
  dist = fabs (dist);

  if ((!focus_ah && !focus_aw) && (!focus_xw && !focus_yh)) {
    fprintf (stderr,
             "Source_gen: %s: Error: No focusing information.\n"
             "            Specify focus_xw, focus_yh or focus_aw, focus_ah\n",
             NAME_CURRENT_COMP);
    exit (-1);
  }
  Lmin = lambda0 - dlambda; /* Angstroem */
  Lmax = lambda0 + dlambda;

  /* compute initial weight factor p_in to get [n/s] */
  if ((I1 > 0 && T1 >= 0)
      || (flux_file && strlen (flux_file) && strcmp (flux_file, "NULL") && strcmp (flux_file, "0"))) { /* the I1,2,3 are usually in [n/s/cm2/st/AA] */
    if (radius)
      source_area = radius * radius * PI * 1e4; /* circular cm^2 */
    else
      source_area = yheight * xwidth * 1e4; /* square cm^2 */
    p_in = source_area;                     /* cm2 */
    p_in *= (Lmax - Lmin);                  /* AA. 1 bin=AA/n */
    if (flux_file && strlen (flux_file) && strcmp (flux_file, "NULL") && strcmp (flux_file, "0") && !flux_file_perAA)
      p_in *= pTable.rows / (Lmax - Lmin);
  } else
    p_in = 1.0 / 4 / PI; /* Small angle approx. */
  p_in /= mcget_ncount ();
  if (!T1 && I1)
    p_in *= I1;

  if (radius == 0 && yheight == 0 && xwidth == 0) {
    fprintf (stderr, "Source_gen: %s: Error: Please specify source geometry (radius, yheight, xwidth)\n", NAME_CURRENT_COMP);
    exit (-1);
  }
  if (focus_xw * focus_yh == 0) {
    fprintf (stderr, "Source_gen: %s: Error: Please specify source target (focus_xw, focus_yh)\n", NAME_CURRENT_COMP);
    exit (-1);
  }
  MPI_MASTER (if (verbose) {
    printf ("Source_gen: component %s ", NAME_CURRENT_COMP);
    if ((yheight == 0) || (xwidth == 0))
      printf ("(disk, radius=%g)", radius);
    else
      printf ("(square %g x %g)", xwidth, yheight);
    if (dist)
      printf ("\n            focusing distance dist=%g area=%g x %g\n", dist, focus_xw, focus_yh);
    printf ("            spectra ");
    printf ("%.3f to %.3f AA (%.3f to %.3f meV)", Lmin, Lmax, 81.81 / Lmax / Lmax, 81.81 / Lmin / Lmin);
    printf ("\n");
    if (flux_file && strlen (flux_file) && strcmp (flux_file, "NULL") && strcmp (flux_file, "0")) {
      printf ("  File %s for flux distribution used. Flux is dPhi/dlambda in [n/s/AA]. \n", flux_file);
      Table_Info (pTable);
    } else if (T1 >= 0 && I1) {
      if (T1 != 0)
        printf ("            T1=%.1f K (%.3f AA)", T1, lambda1);
      if (T2 * I2 != 0)
        printf (", T2=%.1f K (%.3f AA)", T2, lambda2);
      if (T3 * I3 != 0)
        printf (", T3=%.1f K (%.3f AA)", T3, lambda3);
      if (T1)
        printf ("\n");
      printf ("  Flux is dPhi/dlambda in [n/s/cm2].\n");
    } else {
      printf ("  Flux is Phi in [n/s].\n");
    }
    if (xdiv_file && strlen (xdiv_file) && strcmp (xdiv_file, "NULL") && strcmp (xdiv_file, "0"))
      printf ("  File %s x=[%g:%g] [m] xdiv=[%g:%g] [deg] used as horizontal phase space distribution.\n", xdiv_file, pTable_xmin, pTable_xmax, pTable_dxmin,
              pTable_dxmax);
    if (ydiv_file && strlen (ydiv_file) && strcmp (ydiv_file, "NULL") && strcmp (ydiv_file, "0"))
      printf ("  File %s y=[%g:%g] [m] ydiv=[%g:%g] [deg] used as vertical phase space distribution.\n", ydiv_file, pTable_ymin, pTable_ymax, pTable_dymin,
              pTable_dymax);
  } else if (verbose == -1) printf ("Source_gen: component %s inactivated", NAME_CURRENT_COMP););
#line 16443 "./Test_SX.c"
  #undef flux_file
  #undef xdiv_file
  #undef ydiv_file
  #undef radius
  #undef dist
  #undef focus_xw
  #undef focus_yh
  #undef focus_aw
  #undef focus_ah
  #undef E0
  #undef dE
  #undef lambda0
  #undef dlambda
  #undef I1
  #undef yheight
  #undef xwidth
  #undef verbose
  #undef T1
  #undef flux_file_perAA
  #undef flux_file_log
  #undef Lmin
  #undef Lmax
  #undef Emin
  #undef Emax
  #undef T2
  #undef I2
  #undef T3
  #undef I3
  #undef zdepth
  #undef target_index
  #undef p_in
  #undef lambda1
  #undef lambda2
  #undef lambda3
  #undef pTable
  #undef pTable_x
  #undef pTable_y
  #undef pTable_xmin
  #undef pTable_xmax
  #undef pTable_xsum
  #undef pTable_ymin
  #undef pTable_ymax
  #undef pTable_ysum
  #undef pTable_dxmin
  #undef pTable_dxmax
  #undef pTable_dymin
  #undef pTable_dymax
  return(_comp);
} /* class_Source_gen_init */

_class_PSD_monitor *class_PSD_monitor_init(_class_PSD_monitor *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_PSD_init] component PSD=PSD_monitor() INITIALISE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:62]");

#line 63 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp"
  if (xwidth > 0) {
    xmax = xwidth / 2;
    xmin = -xmax;
  }
  if (yheight > 0) {
    ymax = yheight / 2;
    ymin = -ymax;
  }

  if ((xmin >= xmax) || (ymin >= ymax)) {
    printf ("PSD_monitor: %s: Null detection area !\n"
            "ERROR        (xwidth,yheight,xmin,xmax,ymin,ymax). Exiting",
            NAME_CURRENT_COMP);
    exit (0);
  }

  PSD_N = create_darr2d (nx, ny);
  PSD_p = create_darr2d (nx, ny);
  PSD_p2 = create_darr2d (nx, ny);

  // Use instance name for monitor output if no input was given
  if (!strcmp (filename, "\0"))
    sprintf (filename, "%s", NAME_CURRENT_COMP);
#line 16536 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef restore_neutron
  #undef nowritefile
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_init */

_class_Single_crystal *class_Single_crystal_init(_class_Single_crystal *_comp
) {
  #define reflections (_comp->_parameters.reflections)
  #define geometry (_comp->_parameters.geometry)
  #define mosaic_AB (_comp->_parameters.mosaic_AB)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define zdepth (_comp->_parameters.zdepth)
  #define radius (_comp->_parameters.radius)
  #define delta_d_d (_comp->_parameters.delta_d_d)
  #define mosaic (_comp->_parameters.mosaic)
  #define mosaic_a (_comp->_parameters.mosaic_a)
  #define mosaic_b (_comp->_parameters.mosaic_b)
  #define mosaic_c (_comp->_parameters.mosaic_c)
  #define recip_cell (_comp->_parameters.recip_cell)
  #define barns (_comp->_parameters.barns)
  #define ax (_comp->_parameters.ax)
  #define ay (_comp->_parameters.ay)
  #define az (_comp->_parameters.az)
  #define bx (_comp->_parameters.bx)
  #define by (_comp->_parameters.by)
  #define bz (_comp->_parameters.bz)
  #define cx (_comp->_parameters.cx)
  #define cy (_comp->_parameters.cy)
  #define cz (_comp->_parameters.cz)
  #define p_transmit (_comp->_parameters.p_transmit)
  #define sigma_abs (_comp->_parameters.sigma_abs)
  #define sigma_inc (_comp->_parameters.sigma_inc)
  #define aa (_comp->_parameters.aa)
  #define bb (_comp->_parameters.bb)
  #define cc (_comp->_parameters.cc)
  #define order (_comp->_parameters.order)
  #define extra_order (_comp->_parameters.extra_order)
  #define RX (_comp->_parameters.RX)
  #define RY (_comp->_parameters.RY)
  #define powder (_comp->_parameters.powder)
  #define PG (_comp->_parameters.PG)
  #define deltak (_comp->_parameters.deltak)
  #define hkl_info (_comp->_parameters.hkl_info)
  #define mesh (_comp->_parameters.mesh)
  #define hkl_list (_comp->_parameters.hkl_list)
  #define tau_list (_comp->_parameters.tau_list)
  SIG_MESSAGE("[_SX_init] component SX=Single_crystal() INITIALISE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp:1342]");

#line 1343 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"

  double as, bs, cs;
  int i = 0;

  /* transfer input parameters */
  hkl_info.m_delta_d_d = delta_d_d;
  hkl_info.m_a = 0;
  hkl_info.m_b = 0;
  hkl_info.m_c = 0;
  hkl_info.m_aa = aa;
  hkl_info.m_bb = bb;
  hkl_info.m_cc = cc;
  hkl_info.m_ax = ax;
  hkl_info.m_ay = ay;
  hkl_info.m_az = az;
  hkl_info.m_bx = bx;
  hkl_info.m_by = by;
  hkl_info.m_bz = bz;
  hkl_info.m_cx = cx;
  hkl_info.m_cy = cy;
  hkl_info.m_cz = cz;
  hkl_info.sigma_a = sigma_abs;
  hkl_info.sigma_i = sigma_inc;
  hkl_info.recip = recip_cell;

  /* default format h,k,l,F,F2  */
  hkl_info.column_order[0] = 1;
  hkl_info.column_order[1] = 2;
  hkl_info.column_order[2] = 3;
  hkl_info.column_order[3] = 0;
  hkl_info.column_order[4] = 7;
  hkl_info.kix = hkl_info.kiy = hkl_info.kiz = 0;
  hkl_info.nb_reuses = hkl_info.nb_refl = hkl_info.nb_refl_count = 0;
  hkl_info.tau_count = 0;
  hkl_info.flag_barns = barns;

  /* ought to be cleaned up as mosaic_AB now is a proper vector/array and not a define */
  double* mosaic_ABin = mosaic_AB;
  /* Read in structure factors, and do some pre-calculations. */
  if (!read_hkl_data (reflections, &hkl_info, &hkl_list, mosaic, mosaic_a, mosaic_b, mosaic_c, mosaic_ABin)) {
    printf ("Single_crystal: %s: Error: Aborting.\n", NAME_CURRENT_COMP);
    exit (-1);
  }

  if (hkl_info.sigma_a < 0)
    hkl_info.sigma_a = 0;
  if (hkl_info.sigma_i < 0)
    hkl_info.sigma_i = 0;

  if (hkl_info.count) {
    MPI_MASTER (printf ("Single_crystal: %s: Read %d reflections from file '%s'\n", NAME_CURRENT_COMP, hkl_info.count, reflections););
  } else {
    MPI_MASTER (printf ("Single_crystal: %s: Using incoherent elastic scattering only sigma=%g.\n", NAME_CURRENT_COMP, hkl_info.sigma_i););
  }
  /*this should not be in hkl_info*/
  hkl_info.shape = -1; /* -1:no shape, 0:cyl, 1:box, 2:sphere, 3:any-shape  */
  if (geometry && strlen (geometry) && strcmp (geometry, "NULL") && strcmp (geometry, "0")) {
    #ifndef USE_OFF
    fprintf (stderr, "Error: You are attempting to use an OFF geometry without -DUSE_OFF. You will need to recompile with that define set!\n");
    exit (-1);
    #else
    if (mccode_mesh_init_fit (geometry, xwidth, yheight, zdepth, 1, MCCODE_MESH_PROPS_IGNORE, &mesh))
      hkl_info.shape = 3;
    else {
      fprintf (stderr, "Single_crystal: %s: can not use the geometry file %s. Aborting.\n", NAME_CURRENT_COMP, geometry);
      exit (-1);
    }
    if (!mccode_mesh_check_closed (&mesh)) {
      fprintf (stderr, "Single_crystal: %s: the mesh %s is not closed or folds back onto itself (see the error above). Aborting.\n", NAME_CURRENT_COMP, geometry);
      exit (-1);
    }
    #endif
  } else if (xwidth && yheight && zdepth)
    hkl_info.shape = 1; /* box */
  else if (radius > 0 && yheight)
    hkl_info.shape = 0; /* cylinder */
  else if (radius > 0 && !yheight)
    hkl_info.shape = 2; /* sphere */

  if (hkl_info.shape < 0)
    exit (fprintf (stderr,
                   "Single_crystal: %s: sample has invalid dimensions.\n"
                   "ERROR           Please check parameter values (xwidth, yheight, zdepth, radius).\n",
                   NAME_CURRENT_COMP));

  MPI_MASTER (printf ("Single_crystal: %s: Vc=%g [Angs] sigma_abs=%g [barn] sigma_inc=%g [barn] reflections=%s\n", NAME_CURRENT_COMP, hkl_info.V0,
                      hkl_info.sigma_a, hkl_info.sigma_i, reflections&& strlen (reflections) ? reflections : "NULL"););
  if (powder && PG)
    exit (fprintf (stderr,
                   "Single_crystal: %s: powder and PG modes can not be used together!\n"
                   "ERROR           Please use EITHER powder or PG mode.\n",
                   NAME_CURRENT_COMP));

  if (powder && !(order == 1)) {
    fprintf (stderr,
             "Single_crystal: %s: powder mode means implicit choice of no multiple scattering!\n"
             "WARNING setting order=1\n",
             NAME_CURRENT_COMP);
    order = 1;
  }

  if (PG && !(order == 1)) {
    fprintf (stderr,
             "Single_crystal: %s: PG mode means implicit choice of no multiple scattering!\n"
             "WARNING setting order=1\n",
             NAME_CURRENT_COMP);
    order = 1;
  }

  if (order == 0 && extra_order) {
    fprintf (stderr, "Single_crystal: %s: extra_order used while order=0, then this option has no effect\n", NAME_CURRENT_COMP);
  }
  MPI_MASTER (printf ("Direct space lattice orientation:\n"); printf ("  a = [%g %g %g]\n", hkl_info.m_ax, hkl_info.m_ay, hkl_info.m_az);
              printf ("  b = [%g %g %g]\n", hkl_info.m_bx, hkl_info.m_by, hkl_info.m_bz);
              printf ("  c = [%g %g %g]\n", hkl_info.m_cx, hkl_info.m_cy, hkl_info.m_cz); printf ("Reciprocal space lattice orientation:\n");
              printf ("  a* = [%g %g %g]\n", hkl_info.asx, hkl_info.asy, hkl_info.asz); printf ("  b* = [%g %g %g]\n", hkl_info.bsx, hkl_info.bsy, hkl_info.bsz);
              printf ("  c* = [%g %g %g]\n", hkl_info.csx, hkl_info.csy, hkl_info.csz););
#line 16716 "./Test_SX.c"
  #undef reflections
  #undef geometry
  #undef mosaic_AB
  #undef xwidth
  #undef yheight
  #undef zdepth
  #undef radius
  #undef delta_d_d
  #undef mosaic
  #undef mosaic_a
  #undef mosaic_b
  #undef mosaic_c
  #undef recip_cell
  #undef barns
  #undef ax
  #undef ay
  #undef az
  #undef bx
  #undef by
  #undef bz
  #undef cx
  #undef cy
  #undef cz
  #undef p_transmit
  #undef sigma_abs
  #undef sigma_inc
  #undef aa
  #undef bb
  #undef cc
  #undef order
  #undef extra_order
  #undef RX
  #undef RY
  #undef powder
  #undef PG
  #undef deltak
  #undef hkl_info
  #undef mesh
  #undef hkl_list
  #undef tau_list
  return(_comp);
} /* class_Single_crystal_init */

_class_PSD_monitor_4PI *class_PSD_monitor_4PI_init(_class_PSD_monitor_4PI *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define radius (_comp->_parameters.radius)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_Full_mon_init] component Full_mon=PSD_monitor_4PI() INITIALISE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:63]");

#line 64 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp"
  PSD_N = create_darr2d (nx, ny);
  PSD_p = create_darr2d (nx, ny);
  PSD_p2 = create_darr2d (nx, ny);

  // Use instance name for monitor output if no input was given
  if (!strcmp (filename, "\0"))
    sprintf (filename, "%s", NAME_CURRENT_COMP);
#line 16781 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef nowritefile
  #undef radius
  #undef restore_neutron
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_4PI_init */

_class_Beamstop *class_Beamstop_init(_class_Beamstop *_comp
) {
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define radius (_comp->_parameters.radius)
  SIG_MESSAGE("[_BeamStop_init] component BeamStop=Beamstop() INITIALISE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp:50]");

#line 51 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp"
  if (xwidth > 0) {
    xmax = xwidth / 2;
    xmin = -xmax;
  }
  if (yheight > 0) {
    ymax = yheight / 2;
    ymin = -ymax;
  }

  if (xmin == 0 && xmax == 0 && ymin == 0 & ymax == 0 && radius == 0) {
    fprintf (stderr, "Beamstop: %s: Error: give geometry\n", NAME_CURRENT_COMP);
    exit (-1);
  }
#line 16819 "./Test_SX.c"
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef radius
  return(_comp);
} /* class_Beamstop_init */



int init(void) { /* called by mccode_main for Test_SX:INITIALISE */
  DEBUG_INSTR();
  // Initialise rng
  srandom(_hash(mcseed-1));

  /* code_main/parseoptions/readparams sets instrument parameters value */
  stracpy(instrument->_name, "Test_SX", 256);

  /* Instrument 'Test_SX' INITIALISE */
  SIG_MESSAGE("[Test_SX] INITIALISE [Test_SX.instr:53]");
  #define lambda (instrument->_parameters.lambda)
  #define dlambda (instrument->_parameters.dlambda)
  #define L1 (instrument->_parameters.L1)
  #define directbeam (instrument->_parameters.directbeam)
  #define beamstop (instrument->_parameters.beamstop)
  #define reflections (instrument->_parameters.reflections)
  #define SPLITS (instrument->_parameters.SPLITS)
  #define order (instrument->_parameters.order)
  #define inc (instrument->_parameters.inc)
  #define trans (instrument->_parameters.trans)
  #define omega (instrument->_parameters.omega)
{
#line 54 "Test_SX.instr"
  DirectBeam = directbeam;
  #pragma acc update device(DirectBeam)
}
#line 16858 "./Test_SX.c"
  #undef lambda
  #undef dlambda
  #undef L1
  #undef directbeam
  #undef beamstop
  #undef reflections
  #undef SPLITS
  #undef order
  #undef inc
  #undef trans
  #undef omega
  _Origin_setpos(); /* type Progress_bar */
  _Source_setpos(); /* type Source_gen */
  _PSD_setpos(); /* type PSD_monitor */
  _sample_cradle_setpos(); /* type Arm */
  _SX_setpos(); /* type Single_crystal */
  _Full_mon_setpos(); /* type PSD_monitor_4PI */
  _Sph_tun_setpos(); /* type PSD_monitor_4PI */
  _PSDBS_setpos(); /* type PSD_monitor */
  _BeamStop_setpos(); /* type Beamstop */
  _Sph_mon_setpos(); /* type PSD_monitor_4PI */
  _Sph_coh_setpos(); /* type PSD_monitor_4PI */
  _Sph_inc_setpos(); /* type PSD_monitor_4PI */

  /* call iteratively all components INITIALISE */
  class_Progress_bar_init(&_Origin_var);

  class_Source_gen_init(&_Source_var);

  class_PSD_monitor_init(&_PSD_var);


  class_Single_crystal_init(&_SX_var);

  class_PSD_monitor_4PI_init(&_Full_mon_var);

  class_PSD_monitor_4PI_init(&_Sph_tun_var);

  class_PSD_monitor_init(&_PSDBS_var);

  class_Beamstop_init(&_BeamStop_var);

  class_PSD_monitor_4PI_init(&_Sph_mon_var);

  class_PSD_monitor_4PI_init(&_Sph_coh_var);

  class_PSD_monitor_4PI_init(&_Sph_inc_var);

  if (mcdotrace) display();
  DEBUG_INSTR_END();

#ifdef OPENACC
#include <openacc.h>
#pragma acc update device(_Origin_var)
#pragma acc update device(_Source_var)
#pragma acc update device(_PSD_var)
#pragma acc update device(_sample_cradle_var)
#pragma acc update device(_SX_var)
#pragma acc update device(_Full_mon_var)
#pragma acc update device(_Sph_tun_var)
#pragma acc update device(_PSDBS_var)
#pragma acc update device(_BeamStop_var)
#pragma acc update device(_Sph_mon_var)
#pragma acc update device(_Sph_coh_var)
#pragma acc update device(_Sph_inc_var)
#pragma acc update device(_instrument_var)
#endif

  return(0);
} /* init */

/*******************************************************************************
* components TRACE
*******************************************************************************/

#define x (_particle->x)
#define y (_particle->y)
#define z (_particle->z)
#define vx (_particle->vx)
#define vy (_particle->vy)
#define vz (_particle->vz)
#define t (_particle->t)
#define sx (_particle->sx)
#define sy (_particle->sy)
#define sz (_particle->sz)
#define p (_particle->p)
#define mcgravitation (_particle->mcgravitation)
#define mcMagnet (_particle->mcMagnet)
#define allow_backprop (_particle->allow_backprop)
#define _mctmp_a (_particle->_mctmp_a)
#define _mctmp_b (_particle->_mctmp_b)
#define _mctmp_c (_particle->_mctmp_c)
/* if on GPU, globally nullify sprintf,fprintf,printfs   */
/* (Similar defines are available in each comp trace but */
/*  those are not enough to handle external libs etc. )  */
#ifdef OPENACC
#define fprintf(stderr,...) printf(__VA_ARGS__)
#define sprintf(string,...) printf(__VA_ARGS__)
#define exit(...) noprintf()
#define strcmp(a,b) str_comp(a,b)
#define strlen(a) str_len(a)
#endif
#define SCATTERED (_particle->_scattered)
#define RESTORE (_particle->_restore)
#define RESTORE_NEUTRON(_index, ...) _particle->_restore = _index;
#define ABSORB0 do { DEBUG_STATE(); DEBUG_ABSORB(); MAGNET_OFF; ABSORBED++; return; } while(0)
#define ABSORBED (_particle->_absorbed)
#define mcget_run_num() _particle->_uid
#define ABSORB ABSORB0
#pragma acc routine
void class_Progress_bar_trace(_class_Progress_bar *_comp
  , _class_particle *_particle) {
  ABSORBED=SCATTERED=RESTORE=0;
  #define profile (_comp->_parameters.profile)
  #define percent (_comp->_parameters.percent)
  #define flag_save (_comp->_parameters.flag_save)
  #define minutes (_comp->_parameters.minutes)
  #define IntermediateCnts (_comp->_parameters.IntermediateCnts)
  #define StartTime (_comp->_parameters.StartTime)
  #define EndTime (_comp->_parameters.EndTime)
  #define CurrentTime (_comp->_parameters.CurrentTime)
  #define infostring (_comp->_parameters.infostring)
  SIG_MESSAGE("[_Origin_trace] component Origin=Progress_bar() TRACE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp:80]");

#line 81 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp"
  #ifndef OPENACC
  double ncount;
  ncount = mcget_run_num ();
  if (!StartTime) {
    time (&StartTime); /* compute starting time */
    IntermediateCnts = 1e3;
  }
  time_t NowTime;
  time (&NowTime);
  /* compute initial estimate of computation duration */
  if (!EndTime && ncount >= IntermediateCnts) {
    CurrentTime = NowTime;
    if (difftime (NowTime, StartTime) > 10 && ncount) { /* wait 10 sec before writing ETA */
      EndTime = StartTime + (time_t)(difftime (NowTime, StartTime) * (double)mcget_ncount () / ncount);
      IntermediateCnts = 0;
      MPI_MASTER (fprintf (stdout, "\nTrace ETA "); fprintf (stdout, "%s", infostring);
                  if (difftime (EndTime, StartTime) < 60.0) fprintf (stdout, "%g [s] ", difftime (EndTime, StartTime));
                  else if (difftime (EndTime, StartTime) > 3600.0) fprintf (stdout, "%g [h] ", difftime (EndTime, StartTime) / 3600.0);
                  else fprintf (stdout, "%g [min] ", difftime (EndTime, StartTime) / 60.0); fprintf (stdout, "\n"););
    } else
      IntermediateCnts += 1e3;
    fflush (stdout);
  }

  /* display percentage when percent or minutes have reached step */
  if (EndTime && mcget_ncount () && ((minutes && difftime (NowTime, CurrentTime) > minutes * 60) || (percent && !minutes && ncount >= IntermediateCnts))) {
    MPI_MASTER (fprintf (stdout, "%llu %%\n", (unsigned long long)(ncount * 100.0 / mcget_ncount ())); fflush (stdout););
    CurrentTime = NowTime;

    IntermediateCnts = ncount + percent * mcget_ncount () / 100;
    /* check that next intermediate ncount check is a multiple of the desired percentage */
    IntermediateCnts = floor (IntermediateCnts * 100 / percent / mcget_ncount ()) * percent * mcget_ncount () / 100;
    /* raise flag to indicate that we did something */
    SCATTER;
    if (flag_save)
      save (NULL);
  }
  #endif
#line 17022 "./Test_SX.c"
#ifndef NOABSORB_INF_NAN
  /* Check for nan or inf particle parms */ 
  if(isnan(p + t + vx + vy + vz + x + y + z)) ABSORB;
  if(isinf(fabs(p) + fabs(t) + fabs(vx) + fabs(vy) + fabs(vz) + fabs(x) + fabs(y) + fabs(z))) ABSORB;
#else
  if(isnan(p)  ||  isinf(p)) printf("NAN or INF found in p,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(t)  ||  isinf(t)) printf("NAN or INF found in t,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vx) || isinf(vx)) printf("NAN or INF found in vx, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vy) || isinf(vy)) printf("NAN or INF found in vy, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vz) || isinf(vz)) printf("NAN or INF found in vz, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(x)  ||  isinf(x)) printf("NAN or INF found in x,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(y)  ||  isinf(y)) printf("NAN or INF found in y,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(z)  ||  isinf(z)) printf("NAN or INF found in z,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
#endif
  #undef profile
  #undef percent
  #undef flag_save
  #undef minutes
  #undef IntermediateCnts
  #undef StartTime
  #undef EndTime
  #undef CurrentTime
  #undef infostring
  return;
} /* class_Progress_bar_trace */

#pragma acc routine
void class_Source_gen_trace(_class_Source_gen *_comp
  , _class_particle *_particle) {
  ABSORBED=SCATTERED=RESTORE=0;
  #define flux_file (_comp->_parameters.flux_file)
  #define xdiv_file (_comp->_parameters.xdiv_file)
  #define ydiv_file (_comp->_parameters.ydiv_file)
  #define radius (_comp->_parameters.radius)
  #define dist (_comp->_parameters.dist)
  #define focus_xw (_comp->_parameters.focus_xw)
  #define focus_yh (_comp->_parameters.focus_yh)
  #define focus_aw (_comp->_parameters.focus_aw)
  #define focus_ah (_comp->_parameters.focus_ah)
  #define E0 (_comp->_parameters.E0)
  #define dE (_comp->_parameters.dE)
  #define lambda0 (_comp->_parameters.lambda0)
  #define dlambda (_comp->_parameters.dlambda)
  #define I1 (_comp->_parameters.I1)
  #define yheight (_comp->_parameters.yheight)
  #define xwidth (_comp->_parameters.xwidth)
  #define verbose (_comp->_parameters.verbose)
  #define T1 (_comp->_parameters.T1)
  #define flux_file_perAA (_comp->_parameters.flux_file_perAA)
  #define flux_file_log (_comp->_parameters.flux_file_log)
  #define Lmin (_comp->_parameters.Lmin)
  #define Lmax (_comp->_parameters.Lmax)
  #define Emin (_comp->_parameters.Emin)
  #define Emax (_comp->_parameters.Emax)
  #define T2 (_comp->_parameters.T2)
  #define I2 (_comp->_parameters.I2)
  #define T3 (_comp->_parameters.T3)
  #define I3 (_comp->_parameters.I3)
  #define zdepth (_comp->_parameters.zdepth)
  #define target_index (_comp->_parameters.target_index)
  #define p_in (_comp->_parameters.p_in)
  #define lambda1 (_comp->_parameters.lambda1)
  #define lambda2 (_comp->_parameters.lambda2)
  #define lambda3 (_comp->_parameters.lambda3)
  #define pTable (_comp->_parameters.pTable)
  #define pTable_x (_comp->_parameters.pTable_x)
  #define pTable_y (_comp->_parameters.pTable_y)
  #define pTable_xmin (_comp->_parameters.pTable_xmin)
  #define pTable_xmax (_comp->_parameters.pTable_xmax)
  #define pTable_xsum (_comp->_parameters.pTable_xsum)
  #define pTable_ymin (_comp->_parameters.pTable_ymin)
  #define pTable_ymax (_comp->_parameters.pTable_ymax)
  #define pTable_ysum (_comp->_parameters.pTable_ysum)
  #define pTable_dxmin (_comp->_parameters.pTable_dxmin)
  #define pTable_dxmax (_comp->_parameters.pTable_dxmax)
  #define pTable_dymin (_comp->_parameters.pTable_dymin)
  #define pTable_dymax (_comp->_parameters.pTable_dymax)
  SIG_MESSAGE("[_Source_trace] component Source=Source_gen() TRACE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp:471]");

#line 472 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp"
  double dx = 0, dy = 0, xf, yf, rf, pdir, chi, v, r, lambda;
  double Maxwell;

  if (verbose >= 0) {

    z = 0;

    if (radius) {
      chi = 2 * PI * rand01 ();      /* Choose point on source */
      r = sqrt (rand01 ()) * radius; /* with uniform distribution. */
      x = r * cos (chi);
      y = r * sin (chi);
    } else {
      x = xwidth * randpm1 () / 2; /* select point on source (uniform) */
      y = yheight * randpm1 () / 2;
    }
    if (zdepth != 0)
      z = zdepth * randpm1 () / 2;
    /* Assume linear wavelength distribution */
    lambda = lambda0 + dlambda * randpm1 ();
    if (lambda <= 0)
      ABSORB;
    v = K2V * (2 * PI / lambda);

    if (!focus_ah && !focus_aw) {
      randvec_target_rect_real (&xf, &yf, &rf, &pdir, 0, 0, dist, focus_xw, focus_yh, ROT_A_CURRENT_COMP, x, y, z, 2);

      dx = xf - x;
      dy = yf - y;
      rf = sqrt (dx * dx + dy * dy + dist * dist);

      vz = v * dist / rf;
      vy = v * dy / rf;
      vx = v * dx / rf;
    } else {

      randvec_target_rect_angular (&vx, &vy, &vz, &pdir, 0, 0, 1, focus_aw * DEG2RAD, focus_ah * DEG2RAD, ROT_A_CURRENT_COMP);
      dx = vx;
      dy = vy; /* from unit vector */
      rf = 1;
      vx *= v;
      vy *= v;
      vz *= v;
    }
    p = p_in * pdir;

    /* spectral dependency from files or Maxwellians */

    if (flux_file && strlen (flux_file) && strcmp (flux_file, "NULL") && strcmp (flux_file, "0")) {
      double binwidth = Table_Value (pTable, lambda, 1);
      if (flux_file_log)
        binwidth = exp (binwidth);
      p *= binwidth;
    } else

        if (T1 > 0 && I1 > 0) {
      Maxwell = I1 * SG_Maxwell (lambda, T1);
      ; /* 1/AA */

      if ((T2 > 0) && (I2 > 0)) {
        Maxwell += I2 * SG_Maxwell (lambda, T2);
      }
      if ((T3 > 0) && (I3 > 0)) {
        Maxwell += I3 * SG_Maxwell (lambda, T3);
        ;
      }
      p *= Maxwell;
    }

    /* optional x-xdiv and y-ydiv weightening: position=along columns, div=along rows */
    if (xdiv_file && strlen (xdiv_file) && strcmp (xdiv_file, "NULL") && strcmp (xdiv_file, "0") && pTable_xsum > 0) {
      double i, j;
      j = (x - pTable_xmin) / (pTable_xmax - pTable_xmin) * pTable_x.columns;
      i = (atan2 (dx, rf) * RAD2DEG - pTable_dxmin) / (pTable_dxmax - pTable_dxmin) * pTable_x.rows;
      r = Table_Value2d (pTable_x, i, j); /* row, column */
      p *= r / pTable_xsum;
    }
    if (ydiv_file && strlen (ydiv_file) && strcmp (ydiv_file, "NULL") && strcmp (ydiv_file, "0") && pTable_ysum > 0) {
      double i, j;
      j = (y - pTable_ymin) / (pTable_ymax - pTable_ymin) * pTable_y.columns;
      i = (atan2 (dy, rf) * RAD2DEG - pTable_dymin) / (pTable_dymax - pTable_dymin) * pTable_y.rows;
      r = Table_Value2d (pTable_y, i, j);
      p *= r / pTable_ysum;
    }

    SCATTER;
  }
#line 17190 "./Test_SX.c"
#ifndef NOABSORB_INF_NAN
  /* Check for nan or inf particle parms */ 
  if(isnan(p + t + vx + vy + vz + x + y + z)) ABSORB;
  if(isinf(fabs(p) + fabs(t) + fabs(vx) + fabs(vy) + fabs(vz) + fabs(x) + fabs(y) + fabs(z))) ABSORB;
#else
  if(isnan(p)  ||  isinf(p)) printf("NAN or INF found in p,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(t)  ||  isinf(t)) printf("NAN or INF found in t,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vx) || isinf(vx)) printf("NAN or INF found in vx, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vy) || isinf(vy)) printf("NAN or INF found in vy, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vz) || isinf(vz)) printf("NAN or INF found in vz, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(x)  ||  isinf(x)) printf("NAN or INF found in x,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(y)  ||  isinf(y)) printf("NAN or INF found in y,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(z)  ||  isinf(z)) printf("NAN or INF found in z,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
#endif
  #undef flux_file
  #undef xdiv_file
  #undef ydiv_file
  #undef radius
  #undef dist
  #undef focus_xw
  #undef focus_yh
  #undef focus_aw
  #undef focus_ah
  #undef E0
  #undef dE
  #undef lambda0
  #undef dlambda
  #undef I1
  #undef yheight
  #undef xwidth
  #undef verbose
  #undef T1
  #undef flux_file_perAA
  #undef flux_file_log
  #undef Lmin
  #undef Lmax
  #undef Emin
  #undef Emax
  #undef T2
  #undef I2
  #undef T3
  #undef I3
  #undef zdepth
  #undef target_index
  #undef p_in
  #undef lambda1
  #undef lambda2
  #undef lambda3
  #undef pTable
  #undef pTable_x
  #undef pTable_y
  #undef pTable_xmin
  #undef pTable_xmax
  #undef pTable_xsum
  #undef pTable_ymin
  #undef pTable_ymax
  #undef pTable_ysum
  #undef pTable_dxmin
  #undef pTable_dxmax
  #undef pTable_dymin
  #undef pTable_dymax
  return;
} /* class_Source_gen_trace */

#pragma acc routine
void class_PSD_monitor_trace(_class_PSD_monitor *_comp
  , _class_particle *_particle) {
  ABSORBED=SCATTERED=RESTORE=0;
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_PSD_trace] component PSD=PSD_monitor() TRACE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:89]");

#line 90 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp"
  int backprop = allow_backprop; /* set by caller: also count backward hits */
  double t0 = t;
  ALLOW_BACKPROP;
  PROP_Z0;
  if ((backprop || t >= t0) && z == 0.0 && x > xmin && x < xmax && y > ymin && y < ymax) {
    int i = floor ((x - xmin) * nx / (xmax - xmin));
    int j = floor ((y - ymin) * ny / (ymax - ymin));

    double p2 = p * p;
    #pragma acc atomic
    PSD_N[i][j] = PSD_N[i][j] + 1;

    #pragma acc atomic
    PSD_p[i][j] = PSD_p[i][j] + p;

    #pragma acc atomic
    PSD_p2[i][j] = PSD_p2[i][j] + p2;

    SCATTER;
  }
  if (restore_neutron || !SCATTERED) {
    RESTORE_NEUTRON (INDEX_CURRENT_COMP, x, y, z, vx, vy, vz, t, sx, sy, sz, p);
  }
#line 17299 "./Test_SX.c"
#ifndef NOABSORB_INF_NAN
  /* Check for nan or inf particle parms */ 
  if(isnan(p + t + vx + vy + vz + x + y + z)) ABSORB;
  if(isinf(fabs(p) + fabs(t) + fabs(vx) + fabs(vy) + fabs(vz) + fabs(x) + fabs(y) + fabs(z))) ABSORB;
#else
  if(isnan(p)  ||  isinf(p)) printf("NAN or INF found in p,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(t)  ||  isinf(t)) printf("NAN or INF found in t,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vx) || isinf(vx)) printf("NAN or INF found in vx, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vy) || isinf(vy)) printf("NAN or INF found in vy, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vz) || isinf(vz)) printf("NAN or INF found in vz, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(x)  ||  isinf(x)) printf("NAN or INF found in x,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(y)  ||  isinf(y)) printf("NAN or INF found in y,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(z)  ||  isinf(z)) printf("NAN or INF found in z,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
#endif
  #undef nx
  #undef ny
  #undef filename
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef restore_neutron
  #undef nowritefile
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return;
} /* class_PSD_monitor_trace */

#pragma acc routine
void class_Single_crystal_trace(_class_Single_crystal *_comp
  , _class_particle *_particle) {
  ABSORBED=SCATTERED=RESTORE=0;
  #define reflections (_comp->_parameters.reflections)
  #define geometry (_comp->_parameters.geometry)
  #define mosaic_AB (_comp->_parameters.mosaic_AB)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define zdepth (_comp->_parameters.zdepth)
  #define radius (_comp->_parameters.radius)
  #define delta_d_d (_comp->_parameters.delta_d_d)
  #define mosaic (_comp->_parameters.mosaic)
  #define mosaic_a (_comp->_parameters.mosaic_a)
  #define mosaic_b (_comp->_parameters.mosaic_b)
  #define mosaic_c (_comp->_parameters.mosaic_c)
  #define recip_cell (_comp->_parameters.recip_cell)
  #define barns (_comp->_parameters.barns)
  #define ax (_comp->_parameters.ax)
  #define ay (_comp->_parameters.ay)
  #define az (_comp->_parameters.az)
  #define bx (_comp->_parameters.bx)
  #define by (_comp->_parameters.by)
  #define bz (_comp->_parameters.bz)
  #define cx (_comp->_parameters.cx)
  #define cy (_comp->_parameters.cy)
  #define cz (_comp->_parameters.cz)
  #define p_transmit (_comp->_parameters.p_transmit)
  #define sigma_abs (_comp->_parameters.sigma_abs)
  #define sigma_inc (_comp->_parameters.sigma_inc)
  #define aa (_comp->_parameters.aa)
  #define bb (_comp->_parameters.bb)
  #define cc (_comp->_parameters.cc)
  #define order (_comp->_parameters.order)
  #define extra_order (_comp->_parameters.extra_order)
  #define RX (_comp->_parameters.RX)
  #define RY (_comp->_parameters.RY)
  #define powder (_comp->_parameters.powder)
  #define PG (_comp->_parameters.PG)
  #define deltak (_comp->_parameters.deltak)
  #define hkl_info (_comp->_parameters.hkl_info)
  #define mesh (_comp->_parameters.mesh)
  #define hkl_list (_comp->_parameters.hkl_list)
  #define tau_list (_comp->_parameters.tau_list)
  SIG_MESSAGE("[_SX_trace] component SX=Single_crystal() TRACE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp:1463]");

#line 1464 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"
  double t1, t2 = 0;  /* Entry and exit times in sample */
  struct hkl_data* L; /* Structure factor list */
  int i;              /* Index into structure factor list */
                      #ifndef OPENACC
  struct tau_data* T; /* List of reflections close to Ewald sphere */
                      #else
  struct tau_data T[MCSX_REFL_SLIST_SIZE];
  #endif
  int tau_count;              /* Number of reflections close to Ewald sphere*/
  int j;                      /* Index into reflection list */
  int event_counter;          /* scattering event counter */
  double kix, kiy, kiz, ki;   /* Initial wave vector [1/AA] */
  double kfx, kfy, kfz;       /* Final wave vector */
  double v;                   /* Neutron velocity */
  double rho_x, rho_y, rho_z; /* the vector ki - tau */
  double rho;
  double diff;                      /* Deviation from Bragg condition */
  double ox, oy, oz;                /* Origin of Ewald sphere tangent plane */
  double b1x, b1y, b1z;             /* First vector spanning tangent plane */
  double b2x, b2y, b2z;             /* Second vector spanning tangent plane */
  double n11, n12, n22;             /* 2D Gauss description matrix N */
  double det_N;                     /* Determinant of N */
  double inv_n11, inv_n12, inv_n22; /* Inverse of N */
  double l11, l12, l22;             /* Cholesky decomposition L of 1/2*inv(N) */
  double det_L;                     /* Determinant of L */
  double Bt_D_O_x, Bt_D_O_y;        /* Temporaries */
  double y0x, y0y;                  /* Center of 2D Gauss in plane coordinates */
  double alpha;                     /* Offset of 2D Gauss center from 3D center */
  double V0;                        /* Volume of unit cell */
  double l_full;                    /* Neutron path length for transmission */
  double l;                         /* Path length to scattering event */
  double abs_xsect, abs_xlen;       /* Absorption cross section and length */
  double inc_xsect, inc_xlen;       /* Incoherent scattering cross section and length */
  double coh_xlen;                  /* Coherent cross section and length */
  double tot_xsect, tot_xlen;       /* Total cross section and length */
  double z1, z2, y1, y2;            /* Temporaries to choose kf from 2D Gauss */
  double adjust, sum;               /* Temporaries */

  double p_trans;               /* Transmission probability */
  double mc_trans, mc_interact; /* Transmission, interaction MC choices */
  int intersect = 0;
  double theta, phi; /* rotation angles for curved lattice option */

  double curv_xangle;
  double curv_yangle;

  double _vx;
  double _vy;
  double _vz;

  char type; /* type of last event: t=transmit,c=coherent or i=incoherent */
  int itype; /* type of last event: t=1,c=2 or i=3 */

  #ifdef OPENACC
  #ifdef USE_OFF
  mccode_mesh_struct thread_mesh = mesh;
  #endif
  #else
  #define thread_mesh mesh
  #endif

  /* Intersection neutron trajectory / sample (sample surface) */
  if (hkl_info.shape == 0)
    intersect = cylinder_intersect (&t1, &t2, x, y, z, vx, vy, vz, radius, yheight);
  else if (hkl_info.shape == 1)
    intersect = box_intersect (&t1, &t2, x, y, z, vx, vy, vz, xwidth, yheight, zdepth);
  else if (hkl_info.shape == 2)
    intersect = sphere_intersect (&t1, &t2, x, y, z, vx, vy, vz, radius);
  #ifdef USE_OFF
  else if (hkl_info.shape == 3)
    intersect = mccode_mesh_entry_exit (&thread_mesh, coords_set (x, y, z), coords_set (vx, vy, vz), &t1, &t2, NULL);
  #endif
  if (t2 < 0)
    intersect = 0; /* we passed sample volume already */

  if (intersect) { /* Neutron intersects crystal */
    if (t1 > 0)
      PROP_DT (t1); /* Move to crystal surface if not inside */
    v = sqrt (vx * vx + vy * vy + vz * vz);
    ki = V2K * v;
    event_counter = 0;
    abs_xsect = hkl_info.sigma_a * 2200 / v;
    inc_xsect = hkl_info.sigma_i;
    V0 = hkl_info.V0;
    abs_xlen = abs_xsect / V0;
    inc_xlen = inc_xsect / V0;

    /* Scalar cross sections for inc/abs are given in barns, so we need a scaling factor of 100
       to get scattering lengths in m, since V0 is assumed to be in AA*/
    abs_xlen *= 100;
    inc_xlen *= 100;

    L = hkl_list;

    type = '\0';
    itype = 0;

    #ifndef OPENACC
    T = tau_list;
    hkl_info.type = type;
    #endif
    do { /* Loop over multiple scattering events */
      /* Angles for powder randomization */
      double Alpha = 0, Beta = 0, Gamma = 0;
      double lab_vx, lab_vy, lab_vz;

      lab_vx = vx;
      lab_vy = vy;
      lab_vz = vz;

      if (hkl_info.shape == 0)
        intersect = cylinder_intersect (&t1, &t2, x, y, z, vx, vy, vz, radius, yheight);
      else if (hkl_info.shape == 1)
        intersect = box_intersect (&t1, &t2, x, y, z, vx, vy, vz, xwidth, yheight, zdepth);
      else if (hkl_info.shape == 2)
        intersect = sphere_intersect (&t1, &t2, x, y, z, vx, vy, vz, radius);
      #ifdef USE_OFF
      else if (hkl_info.shape == 3)
        intersect = mccode_mesh_entry_exit (&thread_mesh, coords_set (x, y, z), coords_set (vx, vy, vz), &t1, &t2, NULL) == 1;
      #endif
      if (!intersect || t2 * v < -1e-9 || t1 * v > 1e-9) {
        /* neutron is leaving the sample */
        if (hkl_info.flag_warning < 10)
          #ifndef OPENACC
          fprintf (stderr,
                   "Single_crystal: %s: Warning: neutron has unexpectedly left the crystal!\n"
                   "                t1=%g t2=%g x=%g y=%g z=%g vx=%g vy=%g vz=%g\n",
                   NAME_CURRENT_COMP, t1, t2, x, y, z, vx, vy, vz);
        hkl_info.flag_warning++;
        #endif
        break;
      }

      l_full = t2 * v;

      if ((order && !(extra_order) && event_counter >= order) || (order && extra_order && event_counter >= order + extra_order)) {
        // Exit due to truncated order, weight with relevant cross-sections to distance l_full
        p *= exp (-abs_xlen * l_full);
        intersect = 0;
        break;
      }

      /* (1). Compute incoming wave vector ki */
      if (powder) { /* orientation of crystallite is random */
        Alpha = randpm1 () * PI * powder;
        Beta = randpm1 () * PI / 2;
        Gamma = randpm1 () * PI;
        randrotate (&vx, &vy, &vz, Alpha, Beta, Gamma);
      }
      if (PG) { /* orientation of crystallite is random along <c> axis */
        Alpha = randpm1 () * PI * PG;
        PGrotate (&vx, &vy, &vz, Alpha, hkl_info.csx, hkl_info.csy, hkl_info.csz);
      }

      /* ------------------------------------------------------------------------- */
      /* lattice curvature option: rotate neutron velocity */
      /* WARNING: cannot be used together with the PG c-rotation! */
      curv_xangle = 0;
      curv_yangle = 0;

      _vx = vx;
      _vy = vy;
      _vz = vz;

      if (RY) { /* rotate v around x axis based on y pos, for vertical focus */
        curv_yangle = atan2 (y, RY);
        vec_rotate_2d (&vy, &vz, curv_yangle);
        vec_rotate_2d (&sy, &sz, curv_yangle);

        /*changing y,z actually curves the crystal, not only the planes*/
        /*comment out if only curvature of the lattice planes is needed*/
        vec_rotate_2d (&y, &z, curv_yangle);
      }
      if (RX) { /* rotate v around y axis based on x pos, for horizontal focus */
        curv_xangle = atan2 (x, RX);
        vec_rotate_2d (&vx, &vz, curv_xangle);
        vec_rotate_2d (&sx, &sz, curv_xangle);

        /*changing x,z actually curves the crystal, not only the planes*/
        /*comment out if only curvature of the lattice planes is needed*/
        vec_rotate_2d (&x, &z, curv_xangle);
      }

      kix = V2K * vx;
      kiy = V2K * vy;
      kiz = V2K * vz;
      vx = _vx;
      vy = _vy;
      vz = _vz;
      /* ------------------------------------------------------------------------- */

      /* (2). Intersection of Ewald sphere with reciprocal lattice points */

      double coh_xsect = 0, coh_refl = 0;

      // Condition to skip calculation of coherent cross section when, needed for extra_order feature
      if (order == 0 || extra_order == 0 || event_counter < order) {
        #ifndef OPENACC
        /* in case we use 'SPLIT' then consecutive neutrons can be identical when entering here
           and we may skip the hkl_search call. One tau_list is reserved for data for the initial
               ray results so that it potentially can be reused later. */
        T = tau_list;
        if (order == 1 && fabs (kix - hkl_info.kix) < deltak && fabs (kiy - hkl_info.kiy) < deltak && fabs (kiz - hkl_info.kiz) < deltak) {
          hkl_info.nb_reuses++;

          /* Restore in case of matching event (e.g. SPLIT) */
          coh_refl = hkl_info.coh_refl;
          coh_xsect = hkl_info.coh_xsect;
          tau_count = hkl_info.tau_count;
        } else {
          #endif
          /* Max possible tau for this ki with 5*sigma delta-d/d cutoff. */
          double tau_max = 2 * ki / (1 - 5 * hkl_info.m_delta_d_d);

          /* call hkl_search */
          tau_count = hkl_search (L, T, hkl_info.count, hkl_info.V0, kix, kiy, kiz, tau_max, &coh_refl, &coh_xsect);

          /* store ki so that we can check for further SPLIT iterations */
          #ifndef OPENACC
          if (tau_count > hkl_info.max_tau_count) {
            hkl_info.max_tau_count = tau_count;
          }
          if (event_counter == 0) { /* only for incoming neutron */
            hkl_info.kix = kix;
            hkl_info.kiy = kiy;
            hkl_info.kiz = kiz;

            /* Store for potential re-use (e.g. SPLIT) */
            hkl_info.coh_refl = coh_refl;
            hkl_info.coh_xsect = coh_xsect;
            hkl_info.tau_count = tau_count;
            hkl_info.nb_refl += tau_count;
            hkl_info.nb_refl_count++;
          }
        }
        #endif
      } else {
        // When extra_order used, disable coherent scattering after order reached, but continue
        // Set coherent cross section to zero to ignore coherent part
        coh_refl = 0;
        coh_xsect = 0;
        tau_count = 0;
      }

      /* (3). Probabilities of the different possible interactions. */
      /* Cross-sections are in barns = 10**-28 m**2, and unit cell volumes are
         in AA**3 = 10**-30 m**2. Hence a factor of 100 is used to convert
         scattering lengths to m**-1 */
      coh_xlen = coh_xsect / V0;
      if (hkl_info.flag_barns) {
        coh_xlen *= 100;
      } /* else assume fm^2 */
      tot_xlen = abs_xlen + inc_xlen + coh_xlen;

      if (tot_xlen <= 0) {
        ABSORB; // Should we really absorb here? If "nothing" can happen we perhaps ought to "pass" instead?
      }

      /* (5). Transmission */
      p_trans = exp (-tot_xlen * l_full);
      if (!event_counter && p_transmit >= 0 && p_transmit <= 1) {
        mc_trans = p_transmit; /* first event */
      } else {
        mc_trans = p_trans;
      }
      mc_interact = 1 - mc_trans;
      if (mc_trans > 0 && (mc_trans >= 1 || rand01 () < mc_trans)) /* Transmit */
      {
        p *= p_trans / mc_trans;
        intersect = 0;
        if (powder) { /* orientation of crystallite is longer random */
          randderotate (&vx, &vy, &vz, Alpha, Beta, Gamma);
        }
        if (PG) { /* orientation of crystallite is longer random */
          PGderotate (&vx, &vy, &vz, Alpha, hkl_info.csx, hkl_info.csy, hkl_info.csz);
        }

        type = 't';
        if (!itype)
          itype = 1;
        #ifndef OPENACC
        hkl_info.type = type;
        #endif

        break;
        /* This break means that we are leaving the while-loop, exiting the
           crystal by "tunneling". */
      }

      /* Scattering "proper", i.e. coh or incoh */
      if (mc_interact <= 0) /* Protect against rounding errors */
      {
        intersect = 0;
        if (powder) { /* orientation of crystallite is no longer random */
          randderotate (&vx, &vy, &vz, Alpha, Beta, Gamma);
        }
        if (PG) { /* orientation of crystallite is no longer random, rotation around <c> */
          PGderotate (&vx, &vy, &vz, Alpha, hkl_info.csx, hkl_info.csy, hkl_info.csz);
        }
        break;
      }

      /* First-pass considerations: */
      if (!event_counter)
        p *= fabs (1 - p_trans) / mc_interact;
      /* Select a point at which to scatter the neutron, taking
         secondary extinction into account. */
      /* dP(l) = exp(-tot_xlen*l)dl
         P(l<l_0) = [-1/tot_xlen*exp(-tot_xlen*l)]_0^l_0
                  = (1 - exp(-tot_xlen*l0))/tot_xlen
         l = -log(1 - tot_xlen*rand0max(P(l<l_full)))/tot_xlen
       */
      if (tot_xlen * l_full < 1e-6)
        /* For very weak scattering, use simple uniform sampling of scattering
           point to avoid rounding errors. */
        l = rand0max (l_full);
      else
        l = -log (1 - rand0max ((1 - exp (-tot_xlen * l_full)))) / tot_xlen;

      /* Propagate to scattering point in lab space */
      vx = lab_vx;
      vy = lab_vy;
      vz = lab_vz;

      PROP_DT (l / v);
      event_counter++;

      if (PG || powder) {
        /* In case of PG or powder return to crystalite frame after propagation */
        vx = _vx;
        vy = _vy;
        vz = _vz;
      }

      /* (4). Account for the probability of sigma_abs */
      p *= (coh_xlen + inc_xlen) / tot_xlen;
      /* Choose between coherent and incoherent scattering */
      if (coh_xlen == 0 || rand0max (coh_xlen + inc_xlen) <= inc_xlen) {
        /* (6). Incoherent scattering */
        randvec_target_circle (&kix, &kiy, &kiz, NULL, vx, vy, vz, 0);
        vx = kix; /* ki vector is used as tmp var with norm v */
        vy = kiy;
        vz = kiz; /* Go for next scattering event */

        type = 'i';
        if (!itype)
          itype = 2;
        #ifndef OPENACC
        hkl_info.type = type;
        #endif
      } else {
        /* 7. Coherent scattering. Select reciprocal lattice point. */
        if (coh_refl <= 0) {
          ABSORB;
        }
        sum = 0;
        j = hkl_select (T, tau_count, coh_refl, &sum, _particle);
        if (j >= tau_count) {
          #ifndef OPENACC
          if (hkl_info.flag_warning < 10)
            fprintf (stderr,
                     "Single_crystal: Error: Illegal tau search "
                     "(sum=%g, j=%i, tau_count=%i).\n",
                     sum, j, tau_count);
          hkl_info.flag_warning++;
          #endif
          j = tau_count - 1;
        }
        i = T[j].index;
        /* (8). Pick scattered wavevector kf from 2D Gauss distribution. */
        z1 = randnorm ();
        z2 = randnorm ();
        y1 = T[j].l11 * z1 + T[j].y0x;
        y2 = T[j].l12 * z1 + T[j].l22 * z2 + T[j].y0y;
        kfx = T[j].rho_x + T[j].ox + T[j].b1x * y1 + T[j].b2x * y2;
        kfy = T[j].rho_y + T[j].oy + T[j].b1y * y1 + T[j].b2y * y2;
        kfz = T[j].rho_z + T[j].oz + T[j].b1z * y1 + T[j].b2z * y2;

        /* Normalize kf to length of ki, to account for planer
          approximation of the Ewald sphere. */
        adjust = ki / sqrt (kfx * kfx + kfy * kfy + kfz * kfz);
        kfx *= adjust;
        kfy *= adjust;
        kfz *= adjust;
        /* Adjust neutron weight (see manual for explanation). */
        double pmul = T[j].xsect * coh_refl / (coh_xsect * T[j].refl);
        if (!isnan (pmul))
          p *= pmul;
        vx = K2V * (L[i].u1x * kfx + L[i].u2x * kfy + L[i].u3x * kfz);
        vy = K2V * (L[i].u1y * kfx + L[i].u2y * kfy + L[i].u3y * kfz);
        vz = K2V * (L[i].u1z * kfx + L[i].u2z * kfy + L[i].u3z * kfz);

        type = 'c';
        if (!itype)
          itype = 3;
        #ifndef OPENACC
        hkl_info.type = type;
        hkl_info.h = L[i].h;
        hkl_info.k = L[i].k;
        hkl_info.l = L[i].l;
        #endif
      }
      /* ------------------------------------------------------------------------- */
      /* lattice curvature option: rotate back neutron velocity */
      if (RX) {
        vec_rotate_2d (&vx, &vz, -curv_xangle);
        vec_rotate_2d (&sx, &sz, -curv_xangle);

        /*changing x,z actually curves the crystal, not only the planes*/
        /*comment out if only curvature of the lattice planes is needed*/
        vec_rotate_2d (&x, &z, -curv_xangle);
      }
      if (RY) {
        vec_rotate_2d (&vy, &vz, -curv_yangle);
        vec_rotate_2d (&sy, &sz, -curv_yangle);

        /*changing y,z actually curves the crystal, not only the planes*/
        /*comment out if only curvature of the lattice planes is needed*/
        vec_rotate_2d (&y, &z, -curv_yangle);
      }
      /* ------------------------------------------------------------------------- */
      SCATTER;
      if (powder) { /* orientation of crystallite is no longer random */
        randderotate (&vx, &vy, &vz, Alpha, Beta, Gamma);
      }
      if (PG) { /* orientation of crystallite is longer random */
        PGderotate (&vx, &vy, &vz, Alpha, hkl_info.csx, hkl_info.csy, hkl_info.csz);
      }
      /* Repeat loop for next scattering event. */
    } while (intersect); /* end do (intersect) (multiple scattering loop) */
  } /* if intersect */
#line 17809 "./Test_SX.c"
#ifndef NOABSORB_INF_NAN
  /* Check for nan or inf particle parms */ 
  if(isnan(p + t + vx + vy + vz + x + y + z)) ABSORB;
  if(isinf(fabs(p) + fabs(t) + fabs(vx) + fabs(vy) + fabs(vz) + fabs(x) + fabs(y) + fabs(z))) ABSORB;
#else
  if(isnan(p)  ||  isinf(p)) printf("NAN or INF found in p,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(t)  ||  isinf(t)) printf("NAN or INF found in t,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vx) || isinf(vx)) printf("NAN or INF found in vx, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vy) || isinf(vy)) printf("NAN or INF found in vy, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vz) || isinf(vz)) printf("NAN or INF found in vz, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(x)  ||  isinf(x)) printf("NAN or INF found in x,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(y)  ||  isinf(y)) printf("NAN or INF found in y,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(z)  ||  isinf(z)) printf("NAN or INF found in z,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
#endif

  #define Type (_particle->Type)
if (_comp->_index == 5) { // EXTEND 'SX'
#line 84 "Test_SX.instr"
  Type=itype;
  if (DirectBeam==0) {
    if(!SCATTERED) ABSORB;
  }
#line 17832 "./Test_SX.c"
}
  #undef Type

  #undef reflections
  #undef geometry
  #undef mosaic_AB
  #undef xwidth
  #undef yheight
  #undef zdepth
  #undef radius
  #undef delta_d_d
  #undef mosaic
  #undef mosaic_a
  #undef mosaic_b
  #undef mosaic_c
  #undef recip_cell
  #undef barns
  #undef ax
  #undef ay
  #undef az
  #undef bx
  #undef by
  #undef bz
  #undef cx
  #undef cy
  #undef cz
  #undef p_transmit
  #undef sigma_abs
  #undef sigma_inc
  #undef aa
  #undef bb
  #undef cc
  #undef order
  #undef extra_order
  #undef RX
  #undef RY
  #undef powder
  #undef PG
  #undef deltak
  #undef hkl_info
  #undef mesh
  #undef hkl_list
  #undef tau_list
  return;
} /* class_Single_crystal_trace */

#pragma acc routine
void class_PSD_monitor_4PI_trace(_class_PSD_monitor_4PI *_comp
  , _class_particle *_particle) {
  ABSORBED=SCATTERED=RESTORE=0;
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define radius (_comp->_parameters.radius)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_Full_mon_trace] component Full_mon=PSD_monitor_4PI() TRACE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:74]");

#line 75 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp"
  double t0, t1, theta, phi;
  int i, j;

  if (sphere_intersect (&t0, &t1, x, y, z, vx, vy, vz, radius) && t1 > 0) {
    if (t0 < 0)
      t0 = t1;
    /* t0 is now time of intersection with the sphere. */
    mcPROP_DT (t0);

    /* Measure longitude via atan2. Returned values will be in [-PI PI] */
    theta = atan2 (x, z);

    /* Map to nx * [0 1] interval */
    i = floor (nx * 0.5 * (theta / PI + 1));
    if (i >= nx)
      i = nx - 1; /* theta == PI */

    /* Measure latitude via asin(elevation/radius). Returned values will be in [-PI/2 PI/2] */
    phi = asin (fmin (1, fmax (-1, y / radius))); /* y can exceed radius by rounding */

    /* Map to ny * [0 1] interval */
    j = floor (ny * (phi + PI / 2) / PI);
    if (j >= ny)
      j = ny - 1; /* phi == PI/2 */

    double p2 = p * p;
    #pragma acc atomic
    PSD_N[i][j] = PSD_N[i][j] + 1;

    #pragma acc atomic
    PSD_p[i][j] = PSD_p[i][j] + p;

    #pragma acc atomic
    PSD_p2[i][j] = PSD_p2[i][j] + p2;

    SCATTER;
  }
  if (restore_neutron) {
    RESTORE_NEUTRON (INDEX_CURRENT_COMP, x, y, z, vx, vy, vz, t, sx, sy, sz, p);
  }
#line 17935 "./Test_SX.c"
#ifndef NOABSORB_INF_NAN
  /* Check for nan or inf particle parms */ 
  if(isnan(p + t + vx + vy + vz + x + y + z)) ABSORB;
  if(isinf(fabs(p) + fabs(t) + fabs(vx) + fabs(vy) + fabs(vz) + fabs(x) + fabs(y) + fabs(z))) ABSORB;
#else
  if(isnan(p)  ||  isinf(p)) printf("NAN or INF found in p,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(t)  ||  isinf(t)) printf("NAN or INF found in t,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vx) || isinf(vx)) printf("NAN or INF found in vx, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vy) || isinf(vy)) printf("NAN or INF found in vy, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vz) || isinf(vz)) printf("NAN or INF found in vz, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(x)  ||  isinf(x)) printf("NAN or INF found in x,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(y)  ||  isinf(y)) printf("NAN or INF found in y,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(z)  ||  isinf(z)) printf("NAN or INF found in z,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
#endif
  #undef nx
  #undef ny
  #undef filename
  #undef nowritefile
  #undef radius
  #undef restore_neutron
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return;
} /* class_PSD_monitor_4PI_trace */

#pragma acc routine
void class_Beamstop_trace(_class_Beamstop *_comp
  , _class_particle *_particle) {
  ABSORBED=SCATTERED=RESTORE=0;
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define radius (_comp->_parameters.radius)
  SIG_MESSAGE("[_BeamStop_trace] component BeamStop=Beamstop() TRACE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp:67]");

#line 68 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp"
  double Time = t;
  ALLOW_BACKPROP;
  PROP_Z0;
  Time = t - Time;
  if ((Time >= 0) && ((radius != 0) && (x * x + y * y <= radius * radius)) || ((Time >= 0) && (radius == 0) && (x > xmin && x < xmax && y > ymin && y < ymax))) {
    SCATTER;
    ABSORB;
  } else {
    RESTORE_NEUTRON (INDEX_CURRENT_COMP, x, y, z, vx, vy, vz, t, sx, sy, sz, p);
  }
#line 17986 "./Test_SX.c"
#ifndef NOABSORB_INF_NAN
  /* Check for nan or inf particle parms */ 
  if(isnan(p + t + vx + vy + vz + x + y + z)) ABSORB;
  if(isinf(fabs(p) + fabs(t) + fabs(vx) + fabs(vy) + fabs(vz) + fabs(x) + fabs(y) + fabs(z))) ABSORB;
#else
  if(isnan(p)  ||  isinf(p)) printf("NAN or INF found in p,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(t)  ||  isinf(t)) printf("NAN or INF found in t,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vx) || isinf(vx)) printf("NAN or INF found in vx, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vy) || isinf(vy)) printf("NAN or INF found in vy, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(vz) || isinf(vz)) printf("NAN or INF found in vz, %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(x)  ||  isinf(x)) printf("NAN or INF found in x,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(y)  ||  isinf(y)) printf("NAN or INF found in y,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
  if(isnan(z)  ||  isinf(z)) printf("NAN or INF found in z,  %s (particle %lld)\n",_comp->_name,_particle->_uid);
#endif
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef radius
  return;
} /* class_Beamstop_trace */

#define Type (_particle->Type)
/* *****************************************************************************
* instrument 'Test_SX' TRACE
***************************************************************************** */

#ifndef FUNNEL
#pragma acc routine
int raytrace(_class_particle* _particle) { /* single event propagation, called by mccode_main for Test_SX:TRACE */

  /* init variables and counters for TRACE */
  #undef ABSORB0
  #undef ABSORB
  #define ABSORB0 do { DEBUG_ABSORB(); MAGNET_OFF; ABSORBED++;} while(0)
  #define ABSORB ABSORB0
  DEBUG_ENTER();
  DEBUG_STATE();
  _particle->flag_nocoordschange=0; /* Init */
  _class_particle _particle_save=*_particle;
  /* the main iteration loop for one incoming event */
  while (!ABSORBED) { /* iterate event until absorbed */
    /* send particle event to component instance, one after the other */
    /* begin component Origin=Progress_bar() [1] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Origin_var._rotation_is_identity) {
        if(!_Origin_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Origin_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Origin_var._position_relative, _Origin_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 1) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Origin_var._name);
      DEBUG_STATE();
      class_Progress_bar_trace(&_Origin_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Origin [1] */
    /* begin component Source=Source_gen() [2] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Source_var._rotation_is_identity) {
        if(!_Source_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Source_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Source_var._position_relative, _Source_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 2) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Source_var._name);
      DEBUG_STATE();
      class_Source_gen_trace(&_Source_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Source [2] */
    /* begin component PSD=PSD_monitor() [3] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_PSD_var._rotation_is_identity) {
        if(!_PSD_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _PSD_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_PSD_var._position_relative, _PSD_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 3) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_PSD_var._name);
      DEBUG_STATE();
      class_PSD_monitor_trace(&_PSD_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component PSD [3] */
    /* begin component sample_cradle=Arm() [4] */
    if (!ABSORBED && _particle->_index == 4) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle->_index++;
    } /* end component sample_cradle [4] */
#ifndef NOSPLIT
    /* start SPLIT at SX */
    if (!ABSORBED) {
    _class_particle Split_SX_particle=*_particle;
    int Split_SX_counter;
    int SplitS_SX = _instrument_var._parameters.SPLITS;
    #pragma acc loop independent
    for (Split_SX_counter = 0; Split_SX_counter< SplitS_SX; Split_SX_counter++) {
      randstate_t randbackup[RANDSTATE_LEN];
      for (int Split_SX_randstate_idx = 0; Split_SX_randstate_idx < RANDSTATE_LEN; Split_SX_randstate_idx++) {
        randbackup[Split_SX_randstate_idx] = _particle->randstate[Split_SX_randstate_idx];
      }
      if (Split_SX_counter > 0) { DEBUG_LEAVE(); particle_restore(_particle, &_particle_save); DEBUG_STATE(); DEBUG_ENTER(); DEBUG_STATE(); }
      *_particle=Split_SX_particle;
      for (int Split_SX_randstate_idx = 0; Split_SX_randstate_idx < RANDSTATE_LEN; Split_SX_randstate_idx++) {
        _particle->randstate[Split_SX_randstate_idx] = randbackup[Split_SX_randstate_idx];
      }
      p /= SplitS_SX > 0 ? SplitS_SX : 1;
#endif
    /* begin component SX=Single_crystal() [5] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_SX_var._rotation_is_identity) {
        if(!_SX_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _SX_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_SX_var._position_relative, _SX_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 5) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_SX_var._name);
      DEBUG_STATE();
      class_Single_crystal_trace(&_SX_var, _particle); /* contains EXTEND code */
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component SX [5] */
    /* begin component Full_mon=PSD_monitor_4PI() [6] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Full_mon_var._rotation_is_identity) {
        if(!_Full_mon_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Full_mon_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Full_mon_var._position_relative, _Full_mon_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 6) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Full_mon_var._name);
      DEBUG_STATE();
      class_PSD_monitor_4PI_trace(&_Full_mon_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Full_mon [6] */
    /* begin component Sph_tun=PSD_monitor_4PI() [7] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Sph_tun_var._rotation_is_identity) {
        if(!_Sph_tun_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Sph_tun_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Sph_tun_var._position_relative, _Sph_tun_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 7) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Sph_tun_var._name);
      DEBUG_STATE();
      if ((( Type == 1 ))) // conditional WHEN execution
      class_PSD_monitor_4PI_trace(&_Sph_tun_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Sph_tun [7] */
    /* begin component PSDBS=PSD_monitor() [8] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_PSDBS_var._rotation_is_identity) {
        if(!_PSDBS_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _PSDBS_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_PSDBS_var._position_relative, _PSDBS_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 8) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_PSDBS_var._name);
      DEBUG_STATE();
      if ((( _instrument_var._parameters.beamstop ))) // conditional WHEN execution
      class_PSD_monitor_trace(&_PSDBS_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component PSDBS [8] */
    /* begin component BeamStop=Beamstop() [9] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_BeamStop_var._rotation_is_identity) {
        if(!_BeamStop_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _BeamStop_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_BeamStop_var._position_relative, _BeamStop_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 9) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_BeamStop_var._name);
      DEBUG_STATE();
      if ((( _instrument_var._parameters.beamstop ))) // conditional WHEN execution
      class_Beamstop_trace(&_BeamStop_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component BeamStop [9] */
    /* begin component Sph_mon=PSD_monitor_4PI() [10] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Sph_mon_var._rotation_is_identity) {
        if(!_Sph_mon_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Sph_mon_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Sph_mon_var._position_relative, _Sph_mon_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 10) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Sph_mon_var._name);
      DEBUG_STATE();
      class_PSD_monitor_4PI_trace(&_Sph_mon_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Sph_mon [10] */
    /* begin component Sph_coh=PSD_monitor_4PI() [11] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Sph_coh_var._rotation_is_identity) {
        if(!_Sph_coh_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Sph_coh_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Sph_coh_var._position_relative, _Sph_coh_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 11) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Sph_coh_var._name);
      DEBUG_STATE();
      if ((( Type == 3 ))) // conditional WHEN execution
      class_PSD_monitor_4PI_trace(&_Sph_coh_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Sph_coh [11] */
    /* begin component Sph_inc=PSD_monitor_4PI() [12] */
    if (!_particle->flag_nocoordschange) { // flag activated by JUMP to pass coords change
      if (_Sph_inc_var._rotation_is_identity) {
        if(!_Sph_inc_var._position_relative_is_zero) {
          coords_get(coords_add(coords_set(x,y,z), _Sph_inc_var._position_relative),&x, &y, &z);
        }
      } else {
          mccoordschange(_Sph_inc_var._position_relative, _Sph_inc_var._rotation_relative, _particle);
      }
    }
    if (!ABSORBED && _particle->_index == 12) {
      _particle->flag_nocoordschange=0; /* Reset if we came here from a JUMP */
      _particle_save = *_particle;
      DEBUG_COMP(_Sph_inc_var._name);
      DEBUG_STATE();
      if ((( Type == 2 ))) // conditional WHEN execution
      class_PSD_monitor_4PI_trace(&_Sph_inc_var, _particle);
      if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
      _particle->_index++;
      if (!ABSORBED) { DEBUG_STATE(); }
    } /* end component Sph_inc [12] */
#ifndef NOSPLIT
    } /* end SPLIT at SX */
    } /* if (!ABSORBED) relating to SPLIT at SX */
#endif
    if (_particle->_index > 12)
      ABSORBED++; /* absorbed when passed all components */
  } /* while !ABSORBED */

  DEBUG_LEAVE()
  particle_restore(_particle, &_particle_save);
  DEBUG_STATE()

  return(_particle->_index);
} /* raytrace */

/* loop to generate events and call raytrace() propagate them */
void raytrace_all(unsigned long long ncount, unsigned long seed) {

  // if on GPU and mcdotrace just exit
  #ifdef OPENACC
  if (!mcdotrace) {
  #endif

  /* CPU-loop */
  unsigned long long loops;
  loops = ceil((double)ncount/gpu_innerloop);
  /* if on GPU, printf has been globally nullified, re-enable here */
  #ifdef OPENACC
  #undef strlen
  #undef strcmp
  #undef exit
  #undef printf
  #undef sprintf
  #undef fprintf
  #endif

  #ifdef OPENACC
  if (ncount>gpu_innerloop) {
    printf("Defining %llu CPU loops around GPU kernel and adjusting ncount\n",loops);
    mcset_ncount(loops*gpu_innerloop);
  } else {
    #endif
    loops=1;
    gpu_innerloop = ncount;
    #ifdef OPENACC
  }
    #endif

  for (unsigned long long cloop=0; cloop<loops; cloop++) {
    #ifdef OPENACC
    if (loops>1) fprintf(stdout, "%d..", (int)cloop); fflush(stdout);
    #endif

    /* if on GPU, re-nullify printf */
     #ifdef OPENACC
     #undef strlen
     #undef strcmp
     #undef exit
     #undef printf
     #undef sprintf
     #undef fprintf
     #endif

    #pragma acc parallel loop num_gangs(numgangs) vector_length(vecsize)
    for (unsigned long long pidx=0 ; pidx < gpu_innerloop ; pidx++) {
      _class_particle particleN = mcgenstate(); // initial particle
      _class_particle* _particle = &particleN;
      particleN._uid = cloop*gpu_innerloop + pidx;
      #ifdef USE_MPI
      particleN._uid += mpi_node_rank * loops*gpu_innerloop;
      #endif

      srandom(_hash(_hash(seed) + cloop*gpu_innerloop + pidx));

      raytrace(_particle);
    } /* inner for */
  } /* CPU for */
  /* if on GPU, printf has been globally nullified, re-enable here */
     #ifdef OPENACC
     #undef strlen
     #undef strcmp
     #undef exit
     #undef printf
     #undef sprintf
     #undef fprintf
     #endif
  MPI_MASTER(
  printf("*** TRACE end *** \n");
  );

  // if on GPU and mcdotrace just exit
  #ifdef OPENACC
  }
  #endif

} /* raytrace_all */

#endif //no-FUNNEL

#ifdef FUNNEL
// Alternative raytrace algorithm which iterates all particles through
// one component at the time, can remove absorbs from the next loop and
// switch between cpu/gpu.
void raytrace_all_funnel(unsigned long long ncount, unsigned long seed) {

  // if on GPU and mcdotrace just exit
  #ifdef OPENACC
  if (!mcdotrace) {
  #endif
  // set up outer (CPU) loop / particle batches
  unsigned long long loops;

  /* if on GPU, printf has been globally nullified, re-enable here */
   #ifdef OPENACC
   #undef strlen
   #undef strcmp
   #undef exit
   #undef printf
   #undef sprintf
   #undef fprintf
   #endif
  #ifdef OPENACC
  loops = ceil((double)ncount/gpu_innerloop);
  if (ncount>gpu_innerloop) {
    printf("Defining %llu CPU loops around kernel and adjusting ncount\n",loops);
    mcset_ncount(loops*gpu_innerloop);
  } else {
  #endif
    loops=1;
    gpu_innerloop = ncount;
  #ifdef OPENACC
  }
  #endif

  // create particles struct and pointer arrays (same memory used by all batches)
  _class_particle* particles = malloc(gpu_innerloop*sizeof(_class_particle));
  if (!particles) {
    fprintf(stderr, "Error: cannot allocate %llu particles (raytrace_all_funnel). Use a smaller --gpu_innerloop.\n", gpu_innerloop);
    exit(-1);
  }
  _class_particle* split_save_SX = malloc(gpu_innerloop*sizeof(_class_particle));
  if (!split_save_SX) { fprintf(stderr, "Error: cannot allocate SPLIT buffer (raytrace_all_funnel). Use a smaller --gpu_innerloop.\n"); exit(-1); }
  long livebatchsize = gpu_innerloop;

  #undef ABSORB0
  #undef ABSORB
  #define ABSORB0 do { DEBUG_ABSORB(); MAGNET_OFF; ABSORBED++; } while(0)
  #define ABSORB ABSORB0
  // outer loop / particle batches
  for (unsigned long long cloop=0; cloop<loops; cloop++) {
    if (loops>1) fprintf(stdout, "%d..", (int)cloop); fflush(stdout);

    livebatchsize = gpu_innerloop; // a SPLIT in the previous batch may have changed it
    // init particles
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      // generate particle state, set loop index and seed
      particles[pidx] = mcgenstate();
      _class_particle* _particle = particles + pidx;
      _particle->_uid = cloop*gpu_innerloop + pidx;
      #ifdef USE_MPI
      _particle->_uid += mpi_node_rank * loops*gpu_innerloop;
      #endif
      srandom(_hash(_hash(seed) + cloop*gpu_innerloop + pidx)); // _particle->state usage built into srandom macro
    }

    // iterate components

    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx]; // thread-local during the kernel, as in the default loop
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;

      // Origin
    if (!ABSORBED && _particle->_index == 1) {
#ifndef MULTICORE
        if (_Origin_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Origin_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Origin_var._position_relative, _Origin_var._rotation_relative, _particle);
        _particle_save = *_particle;
        class_Progress_bar_trace(&_Origin_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (1 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // Source
    if (!ABSORBED && _particle->_index == 2) {
#ifndef MULTICORE
        if (_Source_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Source_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Source_var._position_relative, _Source_var._rotation_relative, _particle);
        _particle_save = *_particle;
        class_Source_gen_trace(&_Source_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (2 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // PSD
    if (!ABSORBED && _particle->_index == 3) {
#ifndef MULTICORE
        if (_PSD_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _PSD_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_PSD_var._position_relative, _PSD_var._rotation_relative, _particle);
        _particle_save = *_particle;
        class_PSD_monitor_trace(&_PSD_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (3 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // sample_cradle
    if (!ABSORBED && _particle->_index == 4) {
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (4 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif
      particles[pidx] = _particle_local;
    }

    // SPLIT _instrument_var._parameters.SPLITS: exactly SplitS copies of each live ray, in rounds that fit the buffer
    long split_L_SX = funnel_compact(particles, split_save_SX, livebatchsize, gpu_innerloop);
    long SplitS_SX = _instrument_var._parameters.SPLITS; // evaluated once per batch: must not depend on the ray
    for (long split_done_SX = 0; split_L_SX > 0 && split_done_SX < SplitS_SX; split_done_SX += gpu_innerloop / split_L_SX) {
    livebatchsize = funnel_split_expand(particles, split_save_SX, split_L_SX, split_done_SX, SplitS_SX, gpu_innerloop);

    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx]; // thread-local during the kernel, as in the default loop
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;

      // SX
    if (!ABSORBED && _particle->_index == 5) {
#ifndef MULTICORE
        if (_SX_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _SX_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_SX_var._position_relative, _SX_var._rotation_relative, _particle);
        _particle_save = *_particle;
        class_Single_crystal_trace(&_SX_var, _particle); /* contains EXTEND code */
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (5 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // Full_mon
    if (!ABSORBED && _particle->_index == 6) {
#ifndef MULTICORE
        if (_Full_mon_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Full_mon_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Full_mon_var._position_relative, _Full_mon_var._rotation_relative, _particle);
        _particle_save = *_particle;
        class_PSD_monitor_4PI_trace(&_Full_mon_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (6 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // Sph_tun
    if (!ABSORBED && _particle->_index == 7) {
#ifndef MULTICORE
        if (_Sph_tun_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Sph_tun_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Sph_tun_var._position_relative, _Sph_tun_var._rotation_relative, _particle);
        _particle_save = *_particle;
        if ((( Type == 1 ))) // conditional WHEN
        class_PSD_monitor_4PI_trace(&_Sph_tun_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (7 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // PSDBS
    if (!ABSORBED && _particle->_index == 8) {
#ifndef MULTICORE
        if (_PSDBS_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _PSDBS_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_PSDBS_var._position_relative, _PSDBS_var._rotation_relative, _particle);
        _particle_save = *_particle;
        if ((( _instrument_var._parameters.beamstop ))) // conditional WHEN
        class_PSD_monitor_trace(&_PSDBS_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (8 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // BeamStop
    if (!ABSORBED && _particle->_index == 9) {
#ifndef MULTICORE
        if (_BeamStop_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _BeamStop_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_BeamStop_var._position_relative, _BeamStop_var._rotation_relative, _particle);
        _particle_save = *_particle;
        if ((( _instrument_var._parameters.beamstop ))) // conditional WHEN
        class_Beamstop_trace(&_BeamStop_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (9 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // Sph_mon
    if (!ABSORBED && _particle->_index == 10) {
#ifndef MULTICORE
        if (_Sph_mon_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Sph_mon_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Sph_mon_var._position_relative, _Sph_mon_var._rotation_relative, _particle);
        _particle_save = *_particle;
        class_PSD_monitor_4PI_trace(&_Sph_mon_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (10 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // Sph_coh
    if (!ABSORBED && _particle->_index == 11) {
#ifndef MULTICORE
        if (_Sph_coh_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Sph_coh_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Sph_coh_var._position_relative, _Sph_coh_var._rotation_relative, _particle);
        _particle_save = *_particle;
        if ((( Type == 3 ))) // conditional WHEN
        class_PSD_monitor_4PI_trace(&_Sph_coh_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (11 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      // Sph_inc
    if (!ABSORBED && _particle->_index == 12) {
#ifndef MULTICORE
        if (_Sph_inc_var._rotation_is_identity)
          coords_get(coords_add(coords_set(x,y,z), _Sph_inc_var._position_relative),&x, &y, &z);
        else
#endif
          mccoordschange(_Sph_inc_var._position_relative, _Sph_inc_var._rotation_relative, _particle);
        _particle_save = *_particle;
        if ((( Type == 2 ))) // conditional WHEN
        class_PSD_monitor_4PI_trace(&_Sph_inc_var, _particle);
        if (_particle->_restore)
        particle_restore(_particle, &_particle_save);
        _particle->_index++;
      }
#if defined(FUNNEL_KBREAK) && (12 % FUNNEL_KBREAK) == 0
      particles[pidx] = _particle_local;
    }
    #pragma acc parallel loop present(particles[0:livebatchsize])
    for (unsigned long pidx=0 ; pidx < livebatchsize ; pidx++) {
      _class_particle _particle_local = particles[pidx];
      _class_particle* _particle = &_particle_local;
      _class_particle _particle_save;
#endif

      particles[pidx] = _particle_local;
    }
    } // SPLIT rounds

  } // outer loop / particle batches

  free(particles);
  free(split_save_SX);

  printf("\n");
  // if on GPU and mcdotrace just exit
  #ifdef OPENACC
  }
  #endif
} /* raytrace_all_funnel */
#endif // FUNNEL

#undef Type
#undef x
#undef y
#undef z
#undef vx
#undef vy
#undef vz
#undef t
#undef sx
#undef sy
#undef sz
#undef p
#undef mcgravitation
#undef mcMagnet
#undef allow_backprop
#undef _mctmp_a
#undef _mctmp_b
#undef _mctmp_c
#ifdef OPENACC
#undef strlen
#undef strcmp
#undef exit
#undef printf
#undef sprintf
#undef fprintf
#endif
#undef SCATTERED
#undef RESTORE
#undef RESTORE_NEUTRON
#undef STORE_NEUTRON
#undef ABSORBED
#undef ABSORB
#undef ABSORB0
/* *****************************************************************************
* instrument 'Test_SX' and components SAVE
***************************************************************************** */

_class_Progress_bar *class_Progress_bar_save(_class_Progress_bar *_comp
) {
  #define profile (_comp->_parameters.profile)
  #define percent (_comp->_parameters.percent)
  #define flag_save (_comp->_parameters.flag_save)
  #define minutes (_comp->_parameters.minutes)
  #define IntermediateCnts (_comp->_parameters.IntermediateCnts)
  #define StartTime (_comp->_parameters.StartTime)
  #define EndTime (_comp->_parameters.EndTime)
  #define CurrentTime (_comp->_parameters.CurrentTime)
  #define infostring (_comp->_parameters.infostring)
  SIG_MESSAGE("[_Origin_save] component Origin=Progress_bar() SAVE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp:122]");

#line 123 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp"
  MPI_MASTER (fprintf (stdout, "\nSave [%s]\n", instrument_name););
  if (profile && strlen (profile) && strcmp (profile, "NULL") && strcmp (profile, "0")) {
    char filename[256];
    if (!strlen (profile) || !strcmp (profile, "NULL") || !strcmp (profile, "0"))
      strcpy (filename, instrument_name);
    else
      strcpy (filename, profile);
    DETECTOR_OUT_1D ("Intensity profiler", "Component index [1]", "Intensity", "prof", 1, mcNUMCOMP, mcNUMCOMP - 1, &(instrument->counter_N[1]),
                     &(instrument->counter_P[1]), &(instrument->counter_P2[1]), filename);
  }
#line 18841 "./Test_SX.c"
  #undef profile
  #undef percent
  #undef flag_save
  #undef minutes
  #undef IntermediateCnts
  #undef StartTime
  #undef EndTime
  #undef CurrentTime
  #undef infostring
  return(_comp);
} /* class_Progress_bar_save */

_class_PSD_monitor *class_PSD_monitor_save(_class_PSD_monitor *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_PSD_save] component PSD=PSD_monitor() SAVE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:116]");

#line 117 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp"
  if (!nowritefile) {
    DETECTOR_OUT_2D ("PSD monitor", "X position [cm]", "Y position [cm]", xmin * 100.0, xmax * 100.0, ymin * 100.0, ymax * 100.0, nx, ny, &PSD_N[0][0],
                     &PSD_p[0][0], &PSD_p2[0][0], filename);
  }
#line 18877 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef restore_neutron
  #undef nowritefile
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_save */

_class_PSD_monitor_4PI *class_PSD_monitor_4PI_save(_class_PSD_monitor_4PI *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define radius (_comp->_parameters.radius)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_Full_mon_save] component Full_mon=PSD_monitor_4PI() SAVE [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:118]");

#line 119 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp"
  if (!nowritefile) {
    DETECTOR_OUT_2D ("4PI PSD monitor", "Longitude [deg]", "Latitude [deg]", -180, 180, -90, 90, nx, ny, &PSD_N[0][0], &PSD_p[0][0], &PSD_p2[0][0], filename);
  }
#line 18912 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef nowritefile
  #undef radius
  #undef restore_neutron
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_4PI_save */



int save(FILE *handle) { /* called by mccode_main for Test_SX:SAVE */
  if (!handle) siminfo_init(NULL);

  /* call iteratively all components SAVE */
  class_Progress_bar_save(&_Origin_var);


  class_PSD_monitor_save(&_PSD_var);



  class_PSD_monitor_4PI_save(&_Full_mon_var);

  class_PSD_monitor_4PI_save(&_Sph_tun_var);

  class_PSD_monitor_save(&_PSDBS_var);


  class_PSD_monitor_4PI_save(&_Sph_mon_var);

  class_PSD_monitor_4PI_save(&_Sph_coh_var);

  class_PSD_monitor_4PI_save(&_Sph_inc_var);

  if (!handle) siminfo_close(); 

  return(0);
} /* save */

/* *****************************************************************************
* instrument 'Test_SX' and components FINALLY
***************************************************************************** */

_class_Progress_bar *class_Progress_bar_finally(_class_Progress_bar *_comp
) {
  #define profile (_comp->_parameters.profile)
  #define percent (_comp->_parameters.percent)
  #define flag_save (_comp->_parameters.flag_save)
  #define minutes (_comp->_parameters.minutes)
  #define IntermediateCnts (_comp->_parameters.IntermediateCnts)
  #define StartTime (_comp->_parameters.StartTime)
  #define EndTime (_comp->_parameters.EndTime)
  #define CurrentTime (_comp->_parameters.CurrentTime)
  #define infostring (_comp->_parameters.infostring)
  SIG_MESSAGE("[_Origin_finally] component Origin=Progress_bar() FINALLY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp:136]");

#line 137 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp"
  time_t NowTime;
  time (&NowTime);
  fprintf (stdout, "\nFinally [%s: %s]. Time: ", instrument_name, dirname ? dirname : ".");
  if (difftime (NowTime, StartTime) < 60.0)
    fprintf (stdout, "%g [s] ", difftime (NowTime, StartTime));
  else if (difftime (NowTime, StartTime) > 3600.0)
    fprintf (stdout, "%g [h] ", difftime (NowTime, StartTime) / 3600.0);
  else
    fprintf (stdout, "%g [min] ", difftime (NowTime, StartTime) / 60.0);
  fprintf (stdout, "\n");
#line 18984 "./Test_SX.c"
  #undef profile
  #undef percent
  #undef flag_save
  #undef minutes
  #undef IntermediateCnts
  #undef StartTime
  #undef EndTime
  #undef CurrentTime
  #undef infostring
  return(_comp);
} /* class_Progress_bar_finally */

_class_Source_gen *class_Source_gen_finally(_class_Source_gen *_comp
) {
  #define flux_file (_comp->_parameters.flux_file)
  #define xdiv_file (_comp->_parameters.xdiv_file)
  #define ydiv_file (_comp->_parameters.ydiv_file)
  #define radius (_comp->_parameters.radius)
  #define dist (_comp->_parameters.dist)
  #define focus_xw (_comp->_parameters.focus_xw)
  #define focus_yh (_comp->_parameters.focus_yh)
  #define focus_aw (_comp->_parameters.focus_aw)
  #define focus_ah (_comp->_parameters.focus_ah)
  #define E0 (_comp->_parameters.E0)
  #define dE (_comp->_parameters.dE)
  #define lambda0 (_comp->_parameters.lambda0)
  #define dlambda (_comp->_parameters.dlambda)
  #define I1 (_comp->_parameters.I1)
  #define yheight (_comp->_parameters.yheight)
  #define xwidth (_comp->_parameters.xwidth)
  #define verbose (_comp->_parameters.verbose)
  #define T1 (_comp->_parameters.T1)
  #define flux_file_perAA (_comp->_parameters.flux_file_perAA)
  #define flux_file_log (_comp->_parameters.flux_file_log)
  #define Lmin (_comp->_parameters.Lmin)
  #define Lmax (_comp->_parameters.Lmax)
  #define Emin (_comp->_parameters.Emin)
  #define Emax (_comp->_parameters.Emax)
  #define T2 (_comp->_parameters.T2)
  #define I2 (_comp->_parameters.I2)
  #define T3 (_comp->_parameters.T3)
  #define I3 (_comp->_parameters.I3)
  #define zdepth (_comp->_parameters.zdepth)
  #define target_index (_comp->_parameters.target_index)
  #define p_in (_comp->_parameters.p_in)
  #define lambda1 (_comp->_parameters.lambda1)
  #define lambda2 (_comp->_parameters.lambda2)
  #define lambda3 (_comp->_parameters.lambda3)
  #define pTable (_comp->_parameters.pTable)
  #define pTable_x (_comp->_parameters.pTable_x)
  #define pTable_y (_comp->_parameters.pTable_y)
  #define pTable_xmin (_comp->_parameters.pTable_xmin)
  #define pTable_xmax (_comp->_parameters.pTable_xmax)
  #define pTable_xsum (_comp->_parameters.pTable_xsum)
  #define pTable_ymin (_comp->_parameters.pTable_ymin)
  #define pTable_ymax (_comp->_parameters.pTable_ymax)
  #define pTable_ysum (_comp->_parameters.pTable_ysum)
  #define pTable_dxmin (_comp->_parameters.pTable_dxmin)
  #define pTable_dxmax (_comp->_parameters.pTable_dxmax)
  #define pTable_dymin (_comp->_parameters.pTable_dymin)
  #define pTable_dymax (_comp->_parameters.pTable_dymax)
  SIG_MESSAGE("[_Source_finally] component Source=Source_gen() FINALLY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp:562]");

#line 563 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp"
  Table_Free (&pTable);
  Table_Free (&pTable_x);
  Table_Free (&pTable_y);
#line 19052 "./Test_SX.c"
  #undef flux_file
  #undef xdiv_file
  #undef ydiv_file
  #undef radius
  #undef dist
  #undef focus_xw
  #undef focus_yh
  #undef focus_aw
  #undef focus_ah
  #undef E0
  #undef dE
  #undef lambda0
  #undef dlambda
  #undef I1
  #undef yheight
  #undef xwidth
  #undef verbose
  #undef T1
  #undef flux_file_perAA
  #undef flux_file_log
  #undef Lmin
  #undef Lmax
  #undef Emin
  #undef Emax
  #undef T2
  #undef I2
  #undef T3
  #undef I3
  #undef zdepth
  #undef target_index
  #undef p_in
  #undef lambda1
  #undef lambda2
  #undef lambda3
  #undef pTable
  #undef pTable_x
  #undef pTable_y
  #undef pTable_xmin
  #undef pTable_xmax
  #undef pTable_xsum
  #undef pTable_ymin
  #undef pTable_ymax
  #undef pTable_ysum
  #undef pTable_dxmin
  #undef pTable_dxmax
  #undef pTable_dymin
  #undef pTable_dymax
  return(_comp);
} /* class_Source_gen_finally */

_class_PSD_monitor *class_PSD_monitor_finally(_class_PSD_monitor *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_PSD_finally] component PSD=PSD_monitor() FINALLY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:123]");

#line 124 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp"
  destroy_darr2d(PSD_N);
  destroy_darr2d(PSD_p);
  destroy_darr2d(PSD_p2);
#line 19125 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef restore_neutron
  #undef nowritefile
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_finally */

_class_Single_crystal *class_Single_crystal_finally(_class_Single_crystal *_comp
) {
  #define reflections (_comp->_parameters.reflections)
  #define geometry (_comp->_parameters.geometry)
  #define mosaic_AB (_comp->_parameters.mosaic_AB)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define zdepth (_comp->_parameters.zdepth)
  #define radius (_comp->_parameters.radius)
  #define delta_d_d (_comp->_parameters.delta_d_d)
  #define mosaic (_comp->_parameters.mosaic)
  #define mosaic_a (_comp->_parameters.mosaic_a)
  #define mosaic_b (_comp->_parameters.mosaic_b)
  #define mosaic_c (_comp->_parameters.mosaic_c)
  #define recip_cell (_comp->_parameters.recip_cell)
  #define barns (_comp->_parameters.barns)
  #define ax (_comp->_parameters.ax)
  #define ay (_comp->_parameters.ay)
  #define az (_comp->_parameters.az)
  #define bx (_comp->_parameters.bx)
  #define by (_comp->_parameters.by)
  #define bz (_comp->_parameters.bz)
  #define cx (_comp->_parameters.cx)
  #define cy (_comp->_parameters.cy)
  #define cz (_comp->_parameters.cz)
  #define p_transmit (_comp->_parameters.p_transmit)
  #define sigma_abs (_comp->_parameters.sigma_abs)
  #define sigma_inc (_comp->_parameters.sigma_inc)
  #define aa (_comp->_parameters.aa)
  #define bb (_comp->_parameters.bb)
  #define cc (_comp->_parameters.cc)
  #define order (_comp->_parameters.order)
  #define extra_order (_comp->_parameters.extra_order)
  #define RX (_comp->_parameters.RX)
  #define RY (_comp->_parameters.RY)
  #define powder (_comp->_parameters.powder)
  #define PG (_comp->_parameters.PG)
  #define deltak (_comp->_parameters.deltak)
  #define hkl_info (_comp->_parameters.hkl_info)
  #define mesh (_comp->_parameters.mesh)
  #define hkl_list (_comp->_parameters.hkl_list)
  #define tau_list (_comp->_parameters.tau_list)
  SIG_MESSAGE("[_SX_finally] component SX=Single_crystal() FINALLY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp:1898]");

#line 1899 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"
  #ifdef USE_MPI
  if (mpi_node_rank == mpi_node_root) {
    #endif

    if (hkl_info.flag_warning)
      fprintf (stderr, "Single_crystal: %s: Error message was repeated %i times with absorbed neutrons.\n", NAME_CURRENT_COMP, hkl_info.flag_warning);

    /* in case this instance is used in a SPLIT, we can recommend the
       optimal iteration value */
    if (hkl_info.max_tau_count >= MCSX_REFL_SLIST_SIZE) {
      fprintf (stderr, "Warning (%s): The reflection short list buffer was exhausted at least once. Please consider redefining MCSX_REFL_SLIST_SIZE > %d\n",
               NAME_CURRENT_COMP, MCSX_REFL_SLIST_SIZE);
    }

    if (hkl_info.nb_refl_count) {
      double split_iterations = (double)hkl_info.nb_reuses / hkl_info.nb_refl_count + 1;
      double split_optimal = (double)hkl_info.nb_refl / hkl_info.nb_refl_count;
      if (split_optimal > split_iterations + 5)
        printf ("Single_crystal: %s: Info: you may highly improve the computation efficiency by using\n"
                "    SPLIT %i COMPONENT %s=Single_crystal(order=1, ...)\n"
                "  in the instrument description %s.\n",
                NAME_CURRENT_COMP, (int)split_optimal, NAME_CURRENT_COMP, instrument_source);
    }
    #ifdef USE_MPI
  }
  #endif
#line 19214 "./Test_SX.c"
  #undef reflections
  #undef geometry
  #undef mosaic_AB
  #undef xwidth
  #undef yheight
  #undef zdepth
  #undef radius
  #undef delta_d_d
  #undef mosaic
  #undef mosaic_a
  #undef mosaic_b
  #undef mosaic_c
  #undef recip_cell
  #undef barns
  #undef ax
  #undef ay
  #undef az
  #undef bx
  #undef by
  #undef bz
  #undef cx
  #undef cy
  #undef cz
  #undef p_transmit
  #undef sigma_abs
  #undef sigma_inc
  #undef aa
  #undef bb
  #undef cc
  #undef order
  #undef extra_order
  #undef RX
  #undef RY
  #undef powder
  #undef PG
  #undef deltak
  #undef hkl_info
  #undef mesh
  #undef hkl_list
  #undef tau_list
  return(_comp);
} /* class_Single_crystal_finally */

_class_PSD_monitor_4PI *class_PSD_monitor_4PI_finally(_class_PSD_monitor_4PI *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define radius (_comp->_parameters.radius)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_Full_mon_finally] component Full_mon=PSD_monitor_4PI() FINALLY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:125]");

#line 126 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp"
  destroy_darr2d (PSD_N);
  destroy_darr2d (PSD_p);
  destroy_darr2d (PSD_p2);
#line 19275 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef nowritefile
  #undef radius
  #undef restore_neutron
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_4PI_finally */



int finally(void) { /* called by mccode_main for Test_SX:FINALLY */
#pragma acc update host(_Origin_var)
#pragma acc update host(_Source_var)
#pragma acc update host(_PSD_var)
#pragma acc update host(_sample_cradle_var)
#pragma acc update host(_SX_var)
#pragma acc update host(_Full_mon_var)
#pragma acc update host(_Sph_tun_var)
#pragma acc update host(_PSDBS_var)
#pragma acc update host(_BeamStop_var)
#pragma acc update host(_Sph_mon_var)
#pragma acc update host(_Sph_coh_var)
#pragma acc update host(_Sph_inc_var)
#pragma acc update host(_instrument_var)

  siminfo_init(NULL);
  save(siminfo_file); /* save data when simulation ends */

  /* call iteratively all components FINALLY */
  class_Progress_bar_finally(&_Origin_var);

  class_Source_gen_finally(&_Source_var);

  class_PSD_monitor_finally(&_PSD_var);


  class_Single_crystal_finally(&_SX_var);

  class_PSD_monitor_4PI_finally(&_Full_mon_var);

  class_PSD_monitor_4PI_finally(&_Sph_tun_var);

  class_PSD_monitor_finally(&_PSDBS_var);


  class_PSD_monitor_4PI_finally(&_Sph_mon_var);

  class_PSD_monitor_4PI_finally(&_Sph_coh_var);

  class_PSD_monitor_4PI_finally(&_Sph_inc_var);

  siminfo_close(); 

  return(0);
} /* finally */

/* *****************************************************************************
* instrument 'Test_SX' and components DISPLAY
***************************************************************************** */

  #define magnify     mcdis_magnify
  #define line        mcdis_line
  #define dashed_line mcdis_dashed_line
  #define multiline   mcdis_multiline
  #define rectangle   mcdis_rectangle
  #define box         mcdis_box
  #define circle      mcdis_circle
  #define cylinder    mcdis_cylinder
  #define sphere      mcdis_sphere
  #define cone        mcdis_cone
  #define polygon     mcdis_polygon
  #define polyhedron  mcdis_polyhedron
_class_Progress_bar *class_Progress_bar_display(_class_Progress_bar *_comp
) {
  #define profile (_comp->_parameters.profile)
  #define percent (_comp->_parameters.percent)
  #define flag_save (_comp->_parameters.flag_save)
  #define minutes (_comp->_parameters.minutes)
  #define IntermediateCnts (_comp->_parameters.IntermediateCnts)
  #define StartTime (_comp->_parameters.StartTime)
  #define EndTime (_comp->_parameters.EndTime)
  #define CurrentTime (_comp->_parameters.CurrentTime)
  #define infostring (_comp->_parameters.infostring)
  SIG_MESSAGE("[_Origin_display] component Origin=Progress_bar() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp:150]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 151 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/misc/Progress_bar.comp"

#line 19368 "./Test_SX.c"
  #undef profile
  #undef percent
  #undef flag_save
  #undef minutes
  #undef IntermediateCnts
  #undef StartTime
  #undef EndTime
  #undef CurrentTime
  #undef infostring
  return(_comp);
} /* class_Progress_bar_display */

_class_Source_gen *class_Source_gen_display(_class_Source_gen *_comp
) {
  #define flux_file (_comp->_parameters.flux_file)
  #define xdiv_file (_comp->_parameters.xdiv_file)
  #define ydiv_file (_comp->_parameters.ydiv_file)
  #define radius (_comp->_parameters.radius)
  #define dist (_comp->_parameters.dist)
  #define focus_xw (_comp->_parameters.focus_xw)
  #define focus_yh (_comp->_parameters.focus_yh)
  #define focus_aw (_comp->_parameters.focus_aw)
  #define focus_ah (_comp->_parameters.focus_ah)
  #define E0 (_comp->_parameters.E0)
  #define dE (_comp->_parameters.dE)
  #define lambda0 (_comp->_parameters.lambda0)
  #define dlambda (_comp->_parameters.dlambda)
  #define I1 (_comp->_parameters.I1)
  #define yheight (_comp->_parameters.yheight)
  #define xwidth (_comp->_parameters.xwidth)
  #define verbose (_comp->_parameters.verbose)
  #define T1 (_comp->_parameters.T1)
  #define flux_file_perAA (_comp->_parameters.flux_file_perAA)
  #define flux_file_log (_comp->_parameters.flux_file_log)
  #define Lmin (_comp->_parameters.Lmin)
  #define Lmax (_comp->_parameters.Lmax)
  #define Emin (_comp->_parameters.Emin)
  #define Emax (_comp->_parameters.Emax)
  #define T2 (_comp->_parameters.T2)
  #define I2 (_comp->_parameters.I2)
  #define T3 (_comp->_parameters.T3)
  #define I3 (_comp->_parameters.I3)
  #define zdepth (_comp->_parameters.zdepth)
  #define target_index (_comp->_parameters.target_index)
  #define p_in (_comp->_parameters.p_in)
  #define lambda1 (_comp->_parameters.lambda1)
  #define lambda2 (_comp->_parameters.lambda2)
  #define lambda3 (_comp->_parameters.lambda3)
  #define pTable (_comp->_parameters.pTable)
  #define pTable_x (_comp->_parameters.pTable_x)
  #define pTable_y (_comp->_parameters.pTable_y)
  #define pTable_xmin (_comp->_parameters.pTable_xmin)
  #define pTable_xmax (_comp->_parameters.pTable_xmax)
  #define pTable_xsum (_comp->_parameters.pTable_xsum)
  #define pTable_ymin (_comp->_parameters.pTable_ymin)
  #define pTable_ymax (_comp->_parameters.pTable_ymax)
  #define pTable_ysum (_comp->_parameters.pTable_ysum)
  #define pTable_dxmin (_comp->_parameters.pTable_dxmin)
  #define pTable_dxmax (_comp->_parameters.pTable_dxmax)
  #define pTable_dymin (_comp->_parameters.pTable_dymin)
  #define pTable_dymax (_comp->_parameters.pTable_dymax)
  SIG_MESSAGE("[_Source_display] component Source=Source_gen() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp:569]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 570 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/sources/Source_gen.comp"
  double xmin;
  double xmax;
  double ymin;
  double ymax;

  if (radius) {

    circle ("xy", 0, 0, 0, radius);
    if (zdepth) {
      circle ("xy", 0, 0, -zdepth / 2, radius);
      circle ("xy", 0, 0, zdepth / 2, radius);
    }
  } else {
    xmin = -xwidth / 2;
    xmax = xwidth / 2;
    ymin = -yheight / 2;
    ymax = yheight / 2;

    multiline (5, (double)xmin, (double)ymin, 0.0, (double)xmax, (double)ymin, 0.0, (double)xmax, (double)ymax, 0.0, (double)xmin, (double)ymax, 0.0,
               (double)xmin, (double)ymin, 0.0);
    if (zdepth) {
      multiline (5, (double)xmin, (double)ymin, -zdepth / 2, (double)xmax, (double)ymin, -zdepth / 2, (double)xmax, (double)ymax, -zdepth / 2, (double)xmin,
                 (double)ymax, -zdepth / 2, (double)xmin, (double)ymin, -zdepth / 2);
      multiline (5, (double)xmin, (double)ymin, zdepth / 2, (double)xmax, (double)ymin, zdepth / 2, (double)xmax, (double)ymax, zdepth / 2, (double)xmin,
                 (double)ymax, zdepth / 2, (double)xmin, (double)ymin, zdepth / 2);
    }
  }
  if (dist) {
    if (focus_aw)
      focus_xw = dist * tan (focus_aw * DEG2RAD);
    if (focus_ah)
      focus_yh = dist * tan (focus_ah * DEG2RAD);
    dashed_line (0, 0, 0, -focus_xw / 2, -focus_yh / 2, dist, 4);
    dashed_line (0, 0, 0, focus_xw / 2, -focus_yh / 2, dist, 4);
    dashed_line (0, 0, 0, focus_xw / 2, focus_yh / 2, dist, 4);
    dashed_line (0, 0, 0, -focus_xw / 2, focus_yh / 2, dist, 4);
  }
#line 19471 "./Test_SX.c"
  #undef flux_file
  #undef xdiv_file
  #undef ydiv_file
  #undef radius
  #undef dist
  #undef focus_xw
  #undef focus_yh
  #undef focus_aw
  #undef focus_ah
  #undef E0
  #undef dE
  #undef lambda0
  #undef dlambda
  #undef I1
  #undef yheight
  #undef xwidth
  #undef verbose
  #undef T1
  #undef flux_file_perAA
  #undef flux_file_log
  #undef Lmin
  #undef Lmax
  #undef Emin
  #undef Emax
  #undef T2
  #undef I2
  #undef T3
  #undef I3
  #undef zdepth
  #undef target_index
  #undef p_in
  #undef lambda1
  #undef lambda2
  #undef lambda3
  #undef pTable
  #undef pTable_x
  #undef pTable_y
  #undef pTable_xmin
  #undef pTable_xmax
  #undef pTable_xsum
  #undef pTable_ymin
  #undef pTable_ymax
  #undef pTable_ysum
  #undef pTable_dxmin
  #undef pTable_dxmax
  #undef pTable_dymin
  #undef pTable_dymax
  return(_comp);
} /* class_Source_gen_display */

_class_PSD_monitor *class_PSD_monitor_display(_class_PSD_monitor *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_PSD_display] component PSD=PSD_monitor() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp:130]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 131 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor.comp"

  multiline (5, (double)xmin, (double)ymin, 0.0, (double)xmax, (double)ymin, 0.0, (double)xmax, (double)ymax, 0.0, (double)xmin, (double)ymax, 0.0, (double)xmin,
             (double)ymin, 0.0);
#line 19545 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef restore_neutron
  #undef nowritefile
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_display */

_class_Arm *class_Arm_display(_class_Arm *_comp
) {
  SIG_MESSAGE("[_sample_cradle_display] component sample_cradle=Arm() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Arm.comp:68]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 69 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Arm.comp"
  /* A bit ugly; hard-coded dimensions. */
  #ifndef DROP_ARM_ARROWS
  line (0, 0, 0, 0.2, 0, 0);
  line (0, 0, 0, 0, 0.2, 0);
  line (0, 0, 0, 0, 0, 0.2);

  cone (0.2, 0, 0, 0.01, 0.02, 1, 0, 0);
  cone (0, 0.2, 0, 0.01, 0.02, 0, 1, 0);
  cone (0, 0, 0.2, 0.01, 0.02, 0, 0, 1);
  #endif
#line 19579 "./Test_SX.c"
  return(_comp);
} /* class_Arm_display */

_class_Single_crystal *class_Single_crystal_display(_class_Single_crystal *_comp
) {
  #define reflections (_comp->_parameters.reflections)
  #define geometry (_comp->_parameters.geometry)
  #define mosaic_AB (_comp->_parameters.mosaic_AB)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define zdepth (_comp->_parameters.zdepth)
  #define radius (_comp->_parameters.radius)
  #define delta_d_d (_comp->_parameters.delta_d_d)
  #define mosaic (_comp->_parameters.mosaic)
  #define mosaic_a (_comp->_parameters.mosaic_a)
  #define mosaic_b (_comp->_parameters.mosaic_b)
  #define mosaic_c (_comp->_parameters.mosaic_c)
  #define recip_cell (_comp->_parameters.recip_cell)
  #define barns (_comp->_parameters.barns)
  #define ax (_comp->_parameters.ax)
  #define ay (_comp->_parameters.ay)
  #define az (_comp->_parameters.az)
  #define bx (_comp->_parameters.bx)
  #define by (_comp->_parameters.by)
  #define bz (_comp->_parameters.bz)
  #define cx (_comp->_parameters.cx)
  #define cy (_comp->_parameters.cy)
  #define cz (_comp->_parameters.cz)
  #define p_transmit (_comp->_parameters.p_transmit)
  #define sigma_abs (_comp->_parameters.sigma_abs)
  #define sigma_inc (_comp->_parameters.sigma_inc)
  #define aa (_comp->_parameters.aa)
  #define bb (_comp->_parameters.bb)
  #define cc (_comp->_parameters.cc)
  #define order (_comp->_parameters.order)
  #define extra_order (_comp->_parameters.extra_order)
  #define RX (_comp->_parameters.RX)
  #define RY (_comp->_parameters.RY)
  #define powder (_comp->_parameters.powder)
  #define PG (_comp->_parameters.PG)
  #define deltak (_comp->_parameters.deltak)
  #define hkl_info (_comp->_parameters.hkl_info)
  #define mesh (_comp->_parameters.mesh)
  #define hkl_list (_comp->_parameters.hkl_list)
  #define tau_list (_comp->_parameters.tau_list)
  SIG_MESSAGE("[_SX_display] component SX=Single_crystal() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp:1928]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 1929 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/samples/Single_crystal.comp"
  if (hkl_info.shape == 0) { /* cylinder */
    cylinder (0, 0, 0, radius, yheight, 0, 0, 1, 0);
  } else if (hkl_info.shape == 1) { /* box */
    box (0, 0, 0, xwidth, yheight, zdepth, 0, 0, 1, 0);
  } else if (hkl_info.shape == 2) { /* sphere */
    sphere (0, 0, 0, radius);
  } else if (hkl_info.shape == 3) { /* OFF file */
    mccode_mesh_display (&mesh);
  }
#line 19638 "./Test_SX.c"
  #undef reflections
  #undef geometry
  #undef mosaic_AB
  #undef xwidth
  #undef yheight
  #undef zdepth
  #undef radius
  #undef delta_d_d
  #undef mosaic
  #undef mosaic_a
  #undef mosaic_b
  #undef mosaic_c
  #undef recip_cell
  #undef barns
  #undef ax
  #undef ay
  #undef az
  #undef bx
  #undef by
  #undef bz
  #undef cx
  #undef cy
  #undef cz
  #undef p_transmit
  #undef sigma_abs
  #undef sigma_inc
  #undef aa
  #undef bb
  #undef cc
  #undef order
  #undef extra_order
  #undef RX
  #undef RY
  #undef powder
  #undef PG
  #undef deltak
  #undef hkl_info
  #undef mesh
  #undef hkl_list
  #undef tau_list
  return(_comp);
} /* class_Single_crystal_display */

_class_PSD_monitor_4PI *class_PSD_monitor_4PI_display(_class_PSD_monitor_4PI *_comp
) {
  #define nx (_comp->_parameters.nx)
  #define ny (_comp->_parameters.ny)
  #define filename (_comp->_parameters.filename)
  #define nowritefile (_comp->_parameters.nowritefile)
  #define radius (_comp->_parameters.radius)
  #define restore_neutron (_comp->_parameters.restore_neutron)
  #define PSD_N (_comp->_parameters.PSD_N)
  #define PSD_p (_comp->_parameters.PSD_p)
  #define PSD_p2 (_comp->_parameters.PSD_p2)
  SIG_MESSAGE("[_Full_mon_display] component Full_mon=PSD_monitor_4PI() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp:132]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 133 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/monitors/PSD_monitor_4PI.comp"
  circle ("xy", 0, 0, 0, radius);
  circle ("xz", 0, 0, 0, radius);
  circle ("yz", 0, 0, 0, radius);
#line 19700 "./Test_SX.c"
  #undef nx
  #undef ny
  #undef filename
  #undef nowritefile
  #undef radius
  #undef restore_neutron
  #undef PSD_N
  #undef PSD_p
  #undef PSD_p2
  return(_comp);
} /* class_PSD_monitor_4PI_display */

_class_Beamstop *class_Beamstop_display(_class_Beamstop *_comp
) {
  #define xmin (_comp->_parameters.xmin)
  #define xmax (_comp->_parameters.xmax)
  #define ymin (_comp->_parameters.ymin)
  #define ymax (_comp->_parameters.ymax)
  #define xwidth (_comp->_parameters.xwidth)
  #define yheight (_comp->_parameters.yheight)
  #define radius (_comp->_parameters.radius)
  SIG_MESSAGE("[_BeamStop_display] component BeamStop=Beamstop() DISPLAY [/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp:81]");

  printf("MCDISPLAY: component %s\n", _comp->_name);
#line 82 "/zhome/89/0/38697/miniforge3-arm/envs/mcstas-arm/share/mcstas/resources/optics/Beamstop.comp"

  if (radius != 0)
    mcdis_disc (0, 0, 0, radius, 0, 0, 1);
  else
    polygon (4, (double)xmin, (double)ymin, 0.0, (double)xmax, (double)ymin, 0.0, (double)xmax, (double)ymax, 0.0, (double)xmin, (double)ymax, 0.0);
#line 19731 "./Test_SX.c"
  #undef xmin
  #undef xmax
  #undef ymin
  #undef ymax
  #undef xwidth
  #undef yheight
  #undef radius
  return(_comp);
} /* class_Beamstop_display */


  #undef magnify
  #undef line
  #undef dashed_line
  #undef multiline
  #undef rectangle
  #undef box
  #undef circle
  #undef cylinder
  #undef sphere
  #undef cone
  #undef polygon
  #undef polyhedron

int display(void) { /* called by mccode_main for Test_SX:DISPLAY */
  printf("MCDISPLAY: start\n");

  /* call iteratively all components DISPLAY */
  class_Progress_bar_display(&_Origin_var);

  class_Source_gen_display(&_Source_var);

  class_PSD_monitor_display(&_PSD_var);

  class_Arm_display(&_sample_cradle_var);

  class_Single_crystal_display(&_SX_var);

  class_PSD_monitor_4PI_display(&_Full_mon_var);

  class_PSD_monitor_4PI_display(&_Sph_tun_var);

  class_PSD_monitor_display(&_PSDBS_var);

  class_Beamstop_display(&_BeamStop_var);

  class_PSD_monitor_4PI_display(&_Sph_mon_var);

  class_PSD_monitor_4PI_display(&_Sph_coh_var);

  class_PSD_monitor_4PI_display(&_Sph_inc_var);

  printf("MCDISPLAY: end\n");

  return(0);
} /* display */

void* _getvar_parameters(char* compname)
/* enables settings parameters based use of the GETPAR macro */
{
  #ifdef OPENACC
    #define strcmp(a,b) str_comp(a,b)
  #endif
  if (!strcmp(compname, "Origin")) return (void *) &(_Origin_var._parameters);
  if (!strcmp(compname, "Source")) return (void *) &(_Source_var._parameters);
  if (!strcmp(compname, "PSD")) return (void *) &(_PSD_var._parameters);
  if (!strcmp(compname, "sample_cradle")) return (void *) &(_sample_cradle_var._parameters);
  if (!strcmp(compname, "SX")) return (void *) &(_SX_var._parameters);
  if (!strcmp(compname, "Full_mon")) return (void *) &(_Full_mon_var._parameters);
  if (!strcmp(compname, "Sph_tun")) return (void *) &(_Sph_tun_var._parameters);
  if (!strcmp(compname, "PSDBS")) return (void *) &(_PSDBS_var._parameters);
  if (!strcmp(compname, "BeamStop")) return (void *) &(_BeamStop_var._parameters);
  if (!strcmp(compname, "Sph_mon")) return (void *) &(_Sph_mon_var._parameters);
  if (!strcmp(compname, "Sph_coh")) return (void *) &(_Sph_coh_var._parameters);
  if (!strcmp(compname, "Sph_inc")) return (void *) &(_Sph_inc_var._parameters);
  return 0;
}

void* _get_particle_var(char *token, _class_particle *p)
/* enables setpars based use of GET_PARTICLE_DVAR macro and similar */
{
  if (!strcmp(token, "Type")) return (void *) &(p->Type);
  return 0;
}

int _getcomp_index(char* compname)
/* Enables retrieving the component position & rotation when the index is not known.
 * Component indexing into MACROS, e.g., POS_A_COMP_INDEX, are 1-based! */
{
  if (!strcmp(compname, "Origin")) return 1;
  if (!strcmp(compname, "Source")) return 2;
  if (!strcmp(compname, "PSD")) return 3;
  if (!strcmp(compname, "sample_cradle")) return 4;
  if (!strcmp(compname, "SX")) return 5;
  if (!strcmp(compname, "Full_mon")) return 6;
  if (!strcmp(compname, "Sph_tun")) return 7;
  if (!strcmp(compname, "PSDBS")) return 8;
  if (!strcmp(compname, "BeamStop")) return 9;
  if (!strcmp(compname, "Sph_mon")) return 10;
  if (!strcmp(compname, "Sph_coh")) return 11;
  if (!strcmp(compname, "Sph_inc")) return 12;
  return -1;
}

/* embedding file "metadata-r.c" */

#line 1 "metadata-r.c"
/** --- Contents of  metadata-r.c ---------------------------------------------------------------------------------- */
// Created by Gregory Tucker, Data Management Software Centre, European Spallation Source ERIC on 07/07/23.
#ifndef MCCODE_NAME
#include "metadata-r.h"
#endif

char * metadata_table_key_component(char* key){
  char sep[2] = ":\0"; // matches any number of repeated colons
  // look for the separator in the provided key; strtok is allowed to modify the string, so copy it
  char * tok = malloc((strlen(key) + 1) * sizeof(char));
  if (!tok) {
    fprintf(stderr,"Error allocating token\n");
    exit(-1);
  }
  strcpy(tok, key);
  char * pch = strtok(tok, sep); // this *is* the component name (if provided) -- but we need to move the pointer
  if (!pch) pch = ""; // empty or all-colon key: matches no component
  char * comp = malloc((1 + strlen(pch)) * sizeof(char));
  if (!comp) {
    fprintf(stderr,"Error allocating comp\n");
    exit(-1);
  }
  strcpy(comp, pch);
  if (tok) free(tok);
  return comp;
}
char * metadata_table_key_literal(char * key){
  if (strlen(key) == 0) return NULL;
  char sep[3] = ":\0";
  char * tok = malloc((strlen(key) + 1 ) * sizeof(char));
  if (!tok) {
    fprintf(stderr,"Error allocating token\n");
    exit(-1);
  }
  strcpy(tok, key);
  char * pch = strtok(tok, sep); // this *is* the component name (if provided)
  if (pch) pch = strtok(NULL, sep); // either NULL or the literal name
  char * name = NULL;
  if (pch) {
    name = malloc((1 + strlen(pch)) * sizeof(char));
    if (!name) {
      fprintf(stderr,"Error allocating name\n");
	exit(-1);
    }
    strcpy(name, pch);
  }
  if (tok) free(tok);
  return name;
}
int metadata_table_defined(int no, metadata_table_t * tab, char * key){
  if (strlen(key) == 0){
    /* This is 0 instead of `no` independent of any wildcard-matching logic
     * because a caller _already_ knows `no` and can verify
     * that `key` is not "" at call-time. So returning `no` is useless.
     */
    return 0;
  }
  char * comp = metadata_table_key_component(key);
  char * name = metadata_table_key_literal(key);
  // look through the table for the matching component and literal names
  int number = 0;
  for (int i=0; i<no; ++i){
    if (!strcmp(comp, tab[i].source)){
      if (name == NULL || !strcmp(name, tab[i].name)) ++number;
    }
  }
  if (comp) free(comp);
  if (name) free(name);
  return number;
}

char * metadata_table_name(int no, metadata_table_t * tab, char *key){
    if (strlen(key) == 0){
        return NULL;
    }
    char * comp = metadata_table_key_component(key);
    char * name = metadata_table_key_literal(key);
    if (name == NULL) {
        for (int i=0; i<no; ++i){
            if (!strcmp(comp, tab[i].source)){
                name = malloc((strlen(tab[i].name) + 1) * sizeof(char));
		if (!name) {
		  fprintf(stderr,"Error allocating metadata_table_name\n");
		  exit(-1);
		}
                strcpy(name, tab[i].name);
                break;
            }
        }
    } else {
        int found=0;
        for (int i=0; i<no; ++i){
            if (!strcmp(comp, tab[i].source) && !strcmp(name, tab[i].name)) {
                found = 1;
                break;
            }
        }
        if (!found) {
            free(name);
            name = NULL;
        }
    }
    free(comp);
    return name;
}

char * metadata_table_type(int no, metadata_table_t * tab, char * key){
  if (strlen(key) == 0) {
    fprintf(stderr, "Unable to check type of non-existent key\n");
    exit(1);
  }
  char * comp = metadata_table_key_component(key);
  char * name = metadata_table_key_literal(key);
  if (name == NULL){
    fprintf(stderr, "Unable to check type of literal for component %s without its name\n", comp);
    free(comp);
    exit(1);
  }
  char * type = NULL;
  for (int i=0; i<no; ++i){
    if (!strcmp(comp, tab[i].source) && !strcmp(name, tab[i].name)) type = tab[i].type;
  }
  if (comp) free(comp);
  if (name) free(name);
  return type;
}

char * metadata_table_literal(int no, metadata_table_t * tab, char * key){
  if (strlen(key) == 0) {
    fprintf(stderr, "Unable to retrieve literal for non-existent key\n");
    exit(1);
  }
  char * comp = metadata_table_key_component(key);
  char * name = metadata_table_key_literal(key);
  if (name == NULL){
    fprintf(stderr, "Unable to retrieve literal for component %s without its name\n", comp);
    free(comp);
    exit(1);
  }
  char * type = NULL;
  for (int i=0; i<no; ++i){
    if (!strcmp(comp, tab[i].source) && !strcmp(name, tab[i].name)) type = tab[i].value;
  }
  if (comp) free(comp);
  if (name) free(name);
  return type;
}
void metadata_table_print_all_keys(int no, metadata_table_t * tab){
  for (int i=0; i<no; ++i){
    printf("%s::%s ", tab[i].source, tab[i].name);
  }
  printf("\n");
}
int metadata_table_print_all_components(int no, metadata_table_t * tab){
  int count = 0;
  char ** known = malloc(no * sizeof(char*));
  if (!known) {
    fprintf(stderr,"Error allocating table of known metadata\n");
    exit(-1);
  }
  for (int i=0; i<no; ++i){
    int unknown = 1;
    for (int j=0; j<count; ++j) if (!strcmp(tab[i].source, known[j])) unknown = 0;
    if (unknown) known[count++] = tab[i].source;
  }
  size_t nchar = 0;
  for (int i=0; i<count; ++i) nchar += strlen(known[i]) + 1;
  char * line = malloc((nchar + 1) * sizeof(char));
  if (!line) {
    fprintf(stderr,"Error allocating metadata print array\n");
    exit(-1);
  }
  line[0] = '\0';
  for (int i=0; i<count; ++i) {
    if (i) strcat(line, " ");
    strcat(line, known[i]);
  }
  printf("%s\n", line);
  free(line);
  free(known);
  return count;
}
int metadata_table_print_component_keys(int no, metadata_table_t * tab, char * key){
  char * comp = metadata_table_key_component(key);
  char * name = metadata_table_key_literal(key);
  int count = 0;
  for (int i=0; i<no; ++i) if (!strcmp(tab[i].source, comp) && (name == NULL || !strcmp(tab[i].name, name))) {
    if (name == NULL) printf("%s ", tab[i].name);
    ++count;
  }
  if (name != NULL) printf("%d", count); // replace count by strlen(tab[i].value)?
  printf("\n");
  free(comp);
  if (name) free(name);
  return count;
}
/* -------------------------------------------------------------------------------------Contents of  metadata-r.c --- */
#line 20036 "./Test_SX.c"
/* End of file "metadata-r.c". */

/* embedding file "mccode_main.c" */

#line 1 "mccode_main.c"
/*******************************************************************************
* mccode_main: McCode main() function.
*******************************************************************************/
int mccode_main(int argc, char *argv[])
{
  /*  double run_num = 0; */
  time_t  t;
  clock_t ct;

#ifdef USE_MPI
  char mpi_node_name[MPI_MAX_PROCESSOR_NAME];
  int  mpi_node_name_len;
#endif /* USE_MPI */

#ifdef MAC
  argc = ccommand(&argv);
#endif

#ifdef USE_MPI
  MPI_Init(&argc,&argv);
  MPI_Comm_size(MPI_COMM_WORLD, &mpi_node_count); /* get number of nodes */
  MPI_Comm_rank(MPI_COMM_WORLD, &mpi_node_rank);
  /* PW 2026100 - workaround for issue on macOS arm64 with openmpi=5:
    https://github.com/open-mpi/ompi/issues/14558
    MPI_Comm_set_name(MPI_COMM_WORLD, instrument_name); */
  MPI_Get_processor_name(mpi_node_name, &mpi_node_name_len);
#endif /* USE_MPI */

  ct = clock();

  // device and host functional RNG seed
  struct timeval tm;
  gettimeofday(&tm, NULL);
  mcseed = (long) tm.tv_sec*1000000 + tm.tv_usec;
  mcstartdate = (long)tm.tv_sec;  /* set start date before parsing options and creating sim file */
  // init global _particle.randstate for random number use
  // during init(), finally() and display(). NOTE: during trace, a local
  // "_particle" variable is present and thus used instead.
  //
  // PW: srandom deferred until init() since we did not read seed input from commandline
  //srandom(_hash(mcseed-1));

#ifdef USE_MPI
  /* *** print number of nodes *********************************************** */
  if (mpi_node_count > 1) {
    MPI_MASTER(
    printf("Simulation '%s' (%s): running on %i nodes (master is '%s', MPI version %i.%i).\n",
      instrument_name, instrument_source, mpi_node_count, mpi_node_name, MPI_VERSION, MPI_SUBVERSION);
    );
    /* share the same seed, then adapt random seed for each node */
    MPI_Bcast(&mcseed, 1, MPI_LONG, 0, MPI_COMM_WORLD); /* root sends its seed to slaves */
    mcseed += mpi_node_rank; /* make sure we use different seeds per noe */
  }
#endif /* USE_MPI */

#ifdef OPENACC
#ifdef USE_MPI
  int num_devices = acc_get_num_devices(acc_device_nvidia);
  if(num_devices>0){
    int my_device = mpi_node_rank % num_devices;
    acc_set_device_num( my_device, acc_device_nvidia );
    printf("Have found %d GPU devices on rank %d. Will use device %d.\n", num_devices, mpi_node_rank, my_device);
  }else{
    printf("There was an issue probing acc_get_num_devices, fallback to host\n");
    acc_set_device_type( acc_device_host );
  }
#endif
#endif

  /* *** parse options ******************************************************* */
  SIG_MESSAGE("[" __FILE__ "] main START");
  mcformat = getenv(FLAVOR_UPPER "_FORMAT") ?
             getenv(FLAVOR_UPPER "_FORMAT") : FLAVOR_UPPER;
  instrument_exe = argv[0]; /* store the executable path */
  /* read simulation parameters and options */
  mcparseoptions(argc, argv); /* sets output dir and format */


#ifdef USE_MPI
  if (mpi_node_count > 1) {
    /* share the same seed, then adapt random seed for each node */
    MPI_Bcast(&mcseed, 1, MPI_LONG, 0, MPI_COMM_WORLD); /* root sends its seed to slaves */
    mcseed += mpi_node_rank; /* make sure we use different seeds per node */
  }
#endif


/* *** install sig handler, but only once !! after parameters parsing ******* */
#ifndef NOSIGNALS
#ifdef SIGQUIT
  if (signal( SIGQUIT ,sighandler) == SIG_IGN)
    signal( SIGQUIT,SIG_IGN);   /* quit (ASCII FS) */
#endif
#ifdef SIGABRT
  if (signal( SIGABRT ,sighandler) == SIG_IGN)
    signal( SIGABRT,SIG_IGN);   /* used by abort, replace SIGIOT in the future */
#endif
#ifdef SIGTERM
  if (signal( SIGTERM ,sighandler) == SIG_IGN)
    signal( SIGTERM,SIG_IGN);   /* software termination signal from kill */
#endif
#ifdef SIGUSR1
  if (signal( SIGUSR1 ,sighandler) == SIG_IGN)
    signal( SIGUSR1,SIG_IGN);   /* display simulation status */
#endif
#ifdef SIGUSR2
  if (signal( SIGUSR2 ,sighandler) == SIG_IGN)
    signal( SIGUSR2,SIG_IGN);
#endif
#ifdef SIGHUP
  if (signal( SIGHUP ,sighandler) == SIG_IGN)
    signal( SIGHUP,SIG_IGN);
#endif
#ifdef SIGILL
  if (signal( SIGILL ,sighandler) == SIG_IGN)
    signal( SIGILL,SIG_IGN);    /* illegal instruction (not reset when caught) */
#endif
#ifdef SIGFPE
  if (signal( SIGFPE ,sighandler) == SIG_IGN)
    signal( SIGSEGV,SIG_IGN);    /* floating point exception */
#endif
#ifdef SIGBUS
  if (signal( SIGBUS ,sighandler) == SIG_IGN)
    signal( SIGSEGV,SIG_IGN);    /* bus error */
#endif
#ifdef SIGSEGV
  if (signal( SIGSEGV ,sighandler) == SIG_IGN)
    signal( SIGSEGV,SIG_IGN);   /* segmentation violation */
#endif
#endif /* !NOSIGNALS */


  // init executed by master/host
  siminfo_init(NULL); /* open SIM */
  SIG_MESSAGE("[" __FILE__ "] main INITIALISE");
  mctime_init_ns = mccode_time_ns();
  init();
  mctime_init_ns = mccode_time_ns() - mctime_init_ns;

#ifdef USE_NEXUS
  /* store component SETTING parameter values as present at end of INITIALISE */
  MPI_MASTER(
    if (nxhandle && !mcdotrace && mcformat && strcasestr(mcformat, "NeXus"))
      mccomp_param_runtime_nexus_all(nxhandle);
  );
#endif


#ifndef NOSIGNALS
#ifdef SIGINT
  if (signal( SIGINT ,sighandler) == SIG_IGN)
    signal( SIGINT,SIG_IGN);    /* interrupt (rubout) only after INIT */
#endif
#endif /* !NOSIGNALS */

/* ================ main particle generation/propagation loop ================ */
#ifdef USE_MPI
  /* sliced Ncount on each MPI node */
  mcncount = mpi_node_count > 1 ?
    floor(mcncount / mpi_node_count) :
    mcncount; /* number of rays per node */
#endif

// MT specific init, note that per-ray init is empty
#if RNG_ALG == 1
  mt_srandom(mcseed);
#endif


// main raytrace work loop
  mctime_trace_ns = mccode_time_ns();
#ifndef FUNNEL
  // legacy version
  raytrace_all(mcncount, mcseed);
#else
  MPI_MASTER(
  // "funneled" version in which propagation is more parallelizable
  printf("\nNOTE: CPU COMPONENT grammar activated:\n 1) \"FUNNEL\" raytrace algorithm enabled.\n 2) SPLITs run in rounds that fit the buffer. \n");
	     );
  raytrace_all_funnel(mcncount, mcseed);
#endif
  mctime_trace_ns = mccode_time_ns() - mctime_trace_ns;


#ifdef USE_MPI
 /* merge run_num from MPI nodes */
  if (mpi_node_count > 1) {
  double mcrun_num_double = (double)mcrun_num;
  mc_MPI_Sum(&mcrun_num_double, 1);
  mcrun_num = (unsigned long long)mcrun_num_double;
  }
#endif


  // save/finally executed by master node/thread/host
  // All MPI nodes reach this final save together: collective output (e.g.
  // gathering event lists on the master) is only allowed from here on.
  mcsave_final = 1;
  mctime_finally_t0 = mccode_time_ns();
  finally();


#ifdef USE_MPI
  MPI_Finalize();
#endif /* USE_MPI */


  return 0;
} /* mccode_main */
#line 20251 "./Test_SX.c"
/* End of file "mccode_main.c". */

/* end of generated C code ./Test_SX.c */
