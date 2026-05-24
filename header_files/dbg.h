#ifndef __dbg_h__
#define __dbg_h__
//the usual defense against accidentally including the file twice

#include <stdio.h>
#include <errno.h>
#include <string.h>

//start of an #ifdef function that lets you recompile your program so that all of the debug log message are removed
//if you compile with NDEBUG defined, then "no debug" messages will remain.
#ifdef NDEBUG
#define debug(M, ...) 
#else
#define debug(M, ...) fprintf(stderr, "DEBUG %s:%d: " M "\n", \
		__FILE__, __LINE__, ##__VA_ARGS__)
//__VA_ARGS__ => "put whatever they had for extra arguments"
#endif

#define clean_errno() (errno == 0 ? "None" : strerror(errno))

#define log_err(M, ...) fprintf(stderr, \
		"[ERROR] (%s:%d: errno: %s) " M "\n", __FILE__, __LINE__, \
		clean_errno(), ##__VA_ARGS__)

#define log_warn(M, ...) fprintf(stderr, \
		"[WARN] (%s:%d: errno: %s) " M "\n", \
		__FILE__, __LINE__, clean_errno(), ##__VA_ARGS__)

#define log_info(M, ...) fprintf(stderr, "[INFO] (%s:%d) " M "\n", \
		__FILE__, __LINE__, ##__VA_ARGS__)

#define check(A, M, ...) if (!(A)) {\
	log_err(M, ##__VA_ARGS__); errno=0; goto error; }

//sentinel is placed in any part of a function that shouldn't run
#define sentinel(M, ...) { log_err(M, ##__VA_ARGS__);\
	errno=0; goto error; }

//makes sure a pointer is valid
#define check_mem(A) check((A), "Out of memory.")

//An alternative macro, check_debug, which still checks and handles an error, 
//but if the error is common, then it doesn’t bother reporting it. 
//In this one, it will use debug, instead of log_err to report the message
#define check_debug(A, M, ...) if (!(A)) { debug(M, ##__VA_ARGS__); \
	errno=0; goto error; }

#endif
