#include "pgcmp.h"

/*
   intialize array
*/
void create_td_array(void)
{
 int32_t l_len;
 int32_t i;

TRACE_IN(1)

 gv.td_array.num_blocks = gv.td_array.cpus * gv.td_array.segments;

 if ((gv.td_array.block = calloc(gv.td_array.num_blocks, sizeof(block_t))) == NULL) 
 {
    bail(EX_OSERR, "calloc block failed %s", strerror(errno));
 }

 if ((gv.td_array.error_list = calloc(gv.td_array.num_blocks, sizeof(int32_t))) == NULL)
 {
    bail(EX_OSERR, "calloc error_list failed %s", strerror(errno));
 } 

 for(i = 0; i < gv.td_array.num_blocks; i++)
 {
    gv.td_array.block[i].id = i;
    if (i == 0)
    {
       // first
       gv.td_array.block[i].start_key = strdup(" ");
       gv.td_array.block[i].end_key   = strdup(PQgetvalue(g_a_target.worker[0].rset, i, 1));
    }
    else if (i + 1 == gv.td_array.num_blocks)
    {
       // last
       gv.td_array.block[i].start_key = strdup(PQgetvalue(g_a_target.worker[0].rset, i, 0));
       gv.td_array.block[i].end_key   = strdup(" ");
    } 
    else
    {
       // next
       gv.td_array.block[i].start_key = strdup(PQgetvalue(g_a_target.worker[0].rset, i, 0)); 
       gv.td_array.block[i].end_key   = strdup(PQgetvalue(g_a_target.worker[0].rset, i, 1));
    }

    if (g_flags & DBG_VERBOSE_FLG)
    {
       if ((l_len = strlen(gv.td_array.block[i].start_key)) > gv.td_max_key_len)
       {
          gv.td_max_key_len = l_len;
       }

       if ((l_len = strlen(gv.td_array.block[i].end_key)) > gv.td_max_key_len)
       {
          gv.td_max_key_len = l_len;
       }
    }
 }
 PQclear(g_a_target.worker[0].rset);
 
TRACE_OUT(1)
}

/* 
  small table array is 1 block
*/
void create_small_table_block(void)
{
TRACE_IN(1)
  
 // free failed mk_arrays query
 PQclear(g_a_target.worker[0].rset);

 g_flags |= SMALL_TABLE_FLG;
 gv.td_array.cpus      = 1;
 gv.td_array.segments = 1;

 // same blocks for a and b targets
 gv.td_array.num_blocks = 1; 
 if ((gv.td_array.block = calloc(gv.td_array.num_blocks, sizeof(block_t))) == NULL) 
 {
    bail(EX_OSERR, "calloc block failed %s", strerror(errno));
 }

 if ((gv.td_array.error_list = calloc(gv.td_array.num_blocks, sizeof(int32_t))) == NULL)
 {
    bail(EX_OSERR, "calloc error_list failed %s", strerror(errno));
 }
 
TRACE_OUT(1)
}

void reset_td_array(void)
{
 int32_t i;
TRACE_IN(1)

 // reset stats
 for(i = 0; i < gv.td_array.num_blocks; i++)
 {
    gv.td_array.block[i].a_block_rows = 0;
    gv.td_array.block[i].a_not_found  = 0;
    gv.td_array.block[i].b_block_rows = 0;
    gv.td_array.block[i].b_not_found  = 0;
    gv.td_array.block[i].errors       = 0;
    gv.td_array.block[i].not_ok       = 0;
    gv.td_array.block[i].ok           = 0;
 }

 if (gv.td_array.num_blocks > 0)
 {
    gv.td_array.num_error_blocks = 0;
    memset(gv.td_array.error_list, '\0', (gv.td_array.num_blocks) * sizeof(int32_t));
 }

TRACE_OUT(1)
}

/* 
  dealloc array memory
*/
void free_td_array(void)
{
int32_t i;

TRACE_IN(1)

 for(i = 0; i < gv.td_array.num_blocks; i++)
 {
    if (gv.td_array.block[i].start_key != NULL)
    {
       free(gv.td_array.block[i].start_key);
       gv.td_array.block[i].start_key = NULL;
    }

    if (gv.td_array.block[i].end_key != NULL)
    {
       free(gv.td_array.block[i].end_key);
       gv.td_array.block[i].end_key = NULL;
    }
 }

 if (gv.td_array.error_list != NULL)
 {
    free(gv.td_array.error_list);
    gv.td_array.error_list = NULL;
 }

 if (gv.td_array.block != NULL)
 {
    free(gv.td_array.block);
    gv.td_array.block  = NULL;
 }

TRACE_OUT(1)
}
