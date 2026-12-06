#ifndef _H_PROCESS
#define _H_PROCESS

#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

// create connections, alloc memory, and set variables
extern void init(void);
// once per config file
extern void init_a_target(void); 

// process config files
extern int32_t process(void);

// close connections and free variables
extern void cleanup(int32_t p_done);

// remove white space
extern char *ltrim(char *p_buf);
extern char *rtrim(char *p_buf);
extern char *trim(char *p_buf);

// return elapsed time as double
extern double get_elapsed_time(const struct timeval *p_start, 
                               const struct timeval *p_end);

// show stats
extern void debug(void);
#endif
