#include "pgcmp.h"
#include "td_patch.h"
static void write_line(const char *p_keydata);
static void heading(void);

/*
   lock mutux, write report, and unlock mutex.  bail on max_errors
*/
void td_report(int32_t p_target_id,
               worker_t *p_worker,
               const char *p_keydata1, 
               const char *p_keydata2)
{
 int32_t l_rc;

 if ((l_rc = pthread_mutex_lock(&gv.td_write_mutex)) != 0)
 {
    bail(EX_OSERR, "pthread_mutex_lock failed %s", strerror(l_rc));
 }

// WTRACE_IN(2)

 gv.td_error_count++;

 // show heading on first error
 if (gv.td_error_count == 1)
 {
    heading();
 }

 fprintf(gv.outfp, "%c ", p_target_id);
 
 write_line(p_keydata1);

 if (p_keydata2 != NULL)
 {
    fprintf(gv.outfp, " b ");

    write_line(p_keydata2);
 }
 
 fprintf(gv.outfp, "\n");

 if (g_flags & CREATE_PATCH_FLG)
 {
    td_patch(p_target_id, p_keydata1, p_keydata2);
 }

// WTRACE_OUT(2)

 if ((l_rc = pthread_mutex_unlock(&gv.td_write_mutex)) != 0)
 {
    bail(EX_OSERR, "pthread_mutex_unlock failed %s", strerror(l_rc));
 }

}

/*
   format and log line
*/
static void write_line(const char *p_keydata)
{
 char *l_cptr;
 int32_t l_len;

 // remove delimiters from error rows
 l_cptr = strchr(p_keydata+1, GROUP_SEP);
 l_cptr -= 3;
 l_len = l_cptr - p_keydata+1;
 fprintf(gv.outfp, "%.*s,", l_len, p_keydata+1);
 l_cptr += 5;
 fprintf(gv.outfp, "%.*s", (int32_t) strlen(l_cptr) -1, l_cptr);
}

/*
   write target connection info
*/
static void heading(void)
{
 fprintf(gv.outfp, "# a %d %s_%s_%s", 
         gv.a_lineno, g_a_target.host, g_a_target.port, g_a_target.dbname);

 if (g_a_target.object != NULL)
 {
    fprintf(gv.outfp, "_%s", g_a_target.object);
 }

 fprintf(gv.outfp, " != ");

 fprintf(gv.outfp, "b %d %s_%s_%s", 
         gv.b_lineno, g_b_target.host, g_b_target.port, g_b_target.dbname);

 if (g_a_target.object != NULL)
 {
    fprintf(gv.outfp, "_%s", g_b_target.object);
 }

 fprintf(gv.outfp, "\n");

 fprintf(gv.outfp, "# file: %s\n", gv.cfgfile_name);

 fprintf(gv.outfp, "# column names: %s", gv.table_desc.pk_col_names);
 if (gv.table_desc.col_names != NULL)
 {
    fprintf(gv.outfp, ",");
    fprintf(gv.outfp, "%s", gv.table_desc.col_names);
 }

 fprintf(gv.outfp, "\n");

 fprintf(gv.outfp, "# column types: %s", gv.table_desc.pk_col_types);
 if (gv.table_desc.col_types != NULL)
 {
    fprintf(gv.outfp, ",");
    fprintf(gv.outfp, "%s", gv.table_desc.col_types);
 }

 fprintf(gv.outfp, "\n");
}
