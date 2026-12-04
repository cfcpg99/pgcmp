#include "pgcmp.h"

// worker trace functions
#define WTRACE_IN(p_indent) \
if (g_flags & DBG_TRACE_ON_FLG) \
{ \
   if (p_indent == 2) \
   { \
      gv.indent[gv.indent_level++] = '\t'; \
      gv.indent[gv.indent_level] = '\0'; \
   } \
   fprintf(gv.errfp, "%sin  ---> %c[%d] %s %s %5d\n", \
           gv.indent, l_worker->tid, l_worker->id, basename(__FILE__), __func__, __LINE__); \
   if (p_indent > 0 ) \
   { \
      gv.indent[gv.indent_level++] = '\t'; \
      gv.indent[gv.indent_level] = '\0'; \
   } \
}

#define WTRACE_OUT(p_indent) \
if (g_flags & DBG_TRACE_ON_FLG) \
{ \
   if (p_indent != 0) \
   { \
      gv.indent_level--; \
      gv.indent[gv.indent_level] = '\0'; \
   } \
   fprintf(gv.errfp, "%sout ---> %c[%d] %s %s %5d\n", \
           gv.indent, l_worker->tid, l_worker->id, basename(__FILE__), __func__, __LINE__); \
   if (p_indent == 2) \
   { \
      gv.indent_level--; \
      gv.indent[gv.indent_level] = '\0'; \
   } \
}

static int32_t pkey_cmp(const void *p_1, const void *p_2);

void run_workers(void *(*routine)(void *), int32_t p_num_workers)
{
 int32_t i;
 int32_t l_rc = -1;

TRACE_IN(1)

 for(i = 0; i < p_num_workers; i++)
 {
    if (gv.td_target == A_TARGET || gv.td_target == 0)
    {
       g_a_target.worker[i].id  = i;
       g_a_target.worker[i].tid = g_a_target.id;
       if ((l_rc = pthread_create(&g_a_target.worker[i].pthread,
                                  NULL,
                                  routine,
                                  &g_a_target.worker[i])) != 0)
       {
          bail(EX_OSERR, "pthread_create thread a failed %s", strerror(l_rc));
       }
    }

    if (gv.td_target == B_TARGET || gv.td_target == 0)
    {
       g_b_target.worker[i].id  = i;
       g_b_target.worker[i].tid = g_b_target.id;
       if ((l_rc = pthread_create(&g_b_target.worker[i].pthread,
                                  NULL,
                                  routine,
                                  &g_b_target.worker[i])) != 0)
       {
          bail(EX_OSERR, "pthread_create thread b failed %s", strerror(l_rc));
       }
    }
 }

 for(i = 0; i < p_num_workers; i++)
 {
    if (gv.td_target == A_TARGET || gv.td_target == 0)
    { 
       if ((l_rc = pthread_join(g_a_target.worker[i].pthread, NULL)) != 0)
       {
          bail(EX_OSERR, "pthread_join a worker[%d] failed %s", i, strerror(l_rc));
       }
    }
 
    if (gv.td_target == B_TARGET || gv.td_target == 0)
    {
       if ((l_rc = pthread_join(g_b_target.worker[i].pthread, NULL)) != 0)
       { 
          bail(EX_OSERR, "pthread_join b worker[%d] failed %s", i, strerror(l_rc));
       }
   }
 }

 l_rc = EX_OK;

TRACE_OUT(1)
}

void run_ab_workers(void *(*routine1)(void *), void *(*routine2)(void *), int32_t p_num_workers, int32_t p_mode)
{
 worker_t *l_worker;
 int32_t i;
 int32_t l_rc = -1;

TRACE_IN(1)

 if (p_mode == CONCURRENT_MODE)
 {
    for(i = 0; i < p_num_workers; i++)
    {
       if (gv.td_target == A_TARGET || gv.td_target == 0)
       {
          g_a_target.worker[i].id  = i;
          g_a_target.worker[i].tid = g_a_target.id;
          if ((l_rc = pthread_create(&g_a_target.worker[i].pthread,
                                     NULL,
                                     routine1,
                                     &g_a_target.worker[i])) != 0)
          {
             bail(EX_OSERR, "pthread_create thread a failed %s", strerror(l_rc));
          }
       }

       if (gv.td_target == B_TARGET || gv.td_target == 0)
       {
          g_b_target.worker[i].id  = i;
          g_b_target.worker[i].tid = g_b_target.id;
          if ((l_rc = pthread_create(&g_b_target.worker[i].pthread,
                                     NULL,
                                     routine2,
                                     &g_b_target.worker[i])) != 0)
          {
             bail(EX_OSERR, "pthread_create thread b failed %s", strerror(l_rc));
          }
       }
    }

    for(i = 0; i < p_num_workers; i++)
    {
       if (gv.td_target == A_TARGET || gv.td_target == 0)
       {
          if ((l_rc = pthread_join(g_a_target.worker[i].pthread, NULL)) != 0)
          {
             bail(EX_OSERR, "pthread_join a worker[%d] failed %s", i, strerror(l_rc));
          }
       }

       if (gv.td_target == B_TARGET || gv.td_target == 0)
       {
          if ((l_rc = pthread_join(g_b_target.worker[i].pthread, NULL)) != 0)
          {
             bail(EX_OSERR, "pthread_join b worker[%d] failed %s", i, strerror(l_rc));
          }
       }
    }
 }
 else
 {
    l_worker = g_a_target.worker;
    for(i = 0; i < p_num_workers; i++)
    {
       l_worker->id = i;
       l_worker->tid = g_a_target.id;
   
       if ((l_rc = pthread_create(&l_worker->pthread,
                                  NULL,
                                  routine1,
                                  l_worker)) != 0)
       {
          bail(EX_OSERR, "pthread_create thread a failed %s", strerror(l_rc));
       }
       l_worker++;
    }
   
    l_worker = g_a_target.worker;
    for(i = 0; i < p_num_workers; i++)
    {
       if ((l_rc = pthread_join(l_worker->pthread, NULL)) != 0)
       {
          bail(EX_OSERR, "pthread_join a worker[%d] failed %s", i, strerror(l_rc));
       }
   
       l_worker++;
    }
   
    l_worker = g_b_target.worker;
    for(i = 0; i < p_num_workers; i++)
    {
       l_worker->id = i;
       l_worker->tid = g_b_target.id;
   
       if ((l_rc = pthread_create(&l_worker->pthread,
                                  NULL,
                                  routine2,
                                  l_worker)) != 0)
       {
          bail(EX_OSERR, "pthread_create thread a failed %s", strerror(l_rc));
       }
   
       l_worker++;
    }
   
    l_worker = g_b_target.worker;
    for(i = 0; i < p_num_workers; i++)
    {
       if ((l_rc = pthread_join(l_worker->pthread, NULL)) != 0)
       {
          bail(EX_OSERR, "pthread_join a worker[%d] failed %s", i, strerror(l_rc));
       }
       l_worker++;
    }
 }

 l_rc = EX_OK;

TRACE_OUT(1)
}

/*
   postgres query threada
*/
void *query(void *p_arg)
{
  worker_t *l_worker = (worker_t *) p_arg;

WTRACE_IN(0)

  gettimeofday(&l_worker->start_tv, NULL);

  if ((l_worker->rset = pq_exec(&l_worker->pq, l_worker->sql)) == NULL)
  {
     bail(EX_SOFTWARE, "query_worker[%d] pq_exec failed\n%s\n'%s'",
          l_worker->id,
          l_worker->pq.error_msg,
          l_worker->sql);
  }

  l_worker->num_tuples = PQntuples(l_worker->rset);
  l_worker->num_fields = PQnfields(l_worker->rset);

  gettimeofday(&l_worker->end_tv, NULL);
  l_worker->elapsed_time += get_elapsed_time(&l_worker->start_tv, &l_worker->end_tv);

WTRACE_OUT(0)

  pthread_exit(NULL);
}

/*
   create key_data from target a worker results
*/
void *get_a_key_data(void *p_arg)
{
 worker_t *l_worker = (worker_t *) p_arg;
 key_data_t *l_a_key_data;
 char *l_cptr;
 int32_t l_len;
 int32_t i;

WTRACE_IN(0)

 if ((l_worker->key_data = calloc(l_worker->num_tuples, sizeof(key_data_t))) == NULL)
 {
    bail(EX_OSERR, "calloc worker %d a_key rows %d failed %s", 
         l_worker->id, l_worker->num_tuples, strerror(errno));
 }

 l_a_key_data = l_worker->key_data;
 for(i = 0; i < l_worker->num_tuples; i++)
 {
    l_len = PQgetlength(l_worker->rset, i, 0) + PQgetlength(l_worker->rset, i, 1) +2;

    if ((l_a_key_data->pk_data = calloc(l_len, sizeof(char))) == NULL)
    {
       bail(EX_OSERR, "calloc l_a_key_data->pk_data failed %s", strerror(errno));
    }

    memcpy(l_a_key_data->pk_data,  PQgetvalue(l_worker->rset, i, 0), PQgetlength(l_worker->rset, i, 0));
    l_cptr = l_a_key_data->pk_data + PQgetlength(l_worker->rset, i, 0);
    *l_cptr = GROUP_SEP;
    l_cptr++;
    memcpy(l_cptr, PQgetvalue(l_worker->rset, i, 1), PQgetlength(l_worker->rset, i, 1));

    l_a_key_data++;
 }

 l_worker->key_rows = l_worker->num_tuples;

WTRACE_OUT(0)

 pthread_exit(NULL);
}

/*
   create key_data from target b worker results
*/
void *get_b_key_data(void *p_arg)
{
 worker_t *l_worker = (worker_t *) p_arg;
 key_data_t *l_b_key_data;
 char *l_cptr;
 int32_t l_len;
 int32_t i;

WTRACE_IN(0) 

 if ((l_worker->key_data = calloc(l_worker->num_tuples, sizeof(key_data_t))) == NULL)
 {
    bail(EX_OSERR, "calloc worker %d b_key rows %d failed %s",  
         l_worker->id, l_worker->num_tuples, strerror(errno));
 }
    
 l_b_key_data = l_worker->key_data;
 for(i = 0; i < l_worker->num_tuples; i++)
 {
    l_len = PQgetlength(l_worker->rset, i, 0) + PQgetlength(l_worker->rset, i, 1) +2;

    if ((l_b_key_data->pk_data = calloc(l_len, sizeof(char))) == NULL)
    {
       bail(EX_OSERR, "calloc l_b_key_data->pk_data failed %s", strerror(errno));
    }

    memcpy(l_b_key_data->pk_data,  PQgetvalue(l_worker->rset, i, 0), PQgetlength(l_worker->rset, i, 0));
    l_cptr = l_b_key_data->pk_data + PQgetlength(l_worker->rset, i, 0);
    *l_cptr = GROUP_SEP;
    l_cptr++;
    memcpy(l_cptr,  PQgetvalue(l_worker->rset, i, 1), PQgetlength(l_worker->rset, i, 1));

    l_b_key_data++;
 }

 l_worker->key_rows = l_worker->num_tuples;

WTRACE_OUT(0)

 pthread_exit(NULL);
}

/*
  compare a to b
*/
void *cmp_a_key_data(void *p_arg)
{
 worker_t *l_worker = (worker_t *) p_arg;
 block_t *l_error_block;
 key_data_t *l_a_key_data;
 key_data_t *l_b_key_data;
 key_data_t l_key_data;

 int32_t i;

WTRACE_IN(0)

 l_error_block = &gv.td_segment.block[gv.td_segment.error_list[l_worker->error_ix]];
 l_a_key_data = l_worker->key_data;

 qsort(g_b_target.worker[l_worker->id].key_data,
       g_b_target.worker[l_worker->id].key_rows,
       sizeof(key_data_t), 
       pkey_cmp);

 for(i = 0; i < g_a_target.worker[l_worker->id].key_rows && gv.td_error_count < gv.td_max_errors; i++)
 {
    l_key_data.pk_data = l_a_key_data->pk_data;

    if ((l_b_key_data = bsearch(&l_key_data, 
                                g_b_target.worker[l_worker->id].key_data,
                                g_b_target.worker[l_worker->id].key_rows, 
                                sizeof(key_data_t), 
                                pkey_cmp)) != NULL)
    {
 
       if (!strcmp(l_a_key_data->pk_data, l_b_key_data->pk_data))
       { 
          l_a_key_data->ok = OK;
          l_error_block->ok++;
       } 
       else
       {
          l_a_key_data->ok = NOT_OK;
          l_error_block->not_ok++;
          td_report(A_TARGET, l_worker, l_a_key_data->pk_data, l_b_key_data->pk_data);
       }
    }
    else
    {
       l_a_key_data->ok = NOT_FOUND;
       l_error_block->a_not_found++;
       td_report(A_TARGET, l_worker, l_a_key_data->pk_data, NULL);
    }
    
    l_a_key_data++;
 }
   
WTRACE_OUT(0)

 pthread_exit(NULL);
}

/*
  compare b to a 
*/
void *cmp_b_key_data(void *p_arg)
{
 worker_t *l_worker = (worker_t *) p_arg;
 block_t *l_error_block;
 key_data_t *l_b_key_data;
 key_data_t l_key_data;
 int32_t i;

WTRACE_IN(0)

 // only worker->id 0 used when SMALL_TABLE_FLG
 if (g_flags & SMALL_TABLE_FLG && g_a_target.worker[l_worker->id].key_rows == 0)
 {
WTRACE_OUT(0)
    pthread_exit(NULL);
 }

 l_error_block = &gv.td_segment.block[gv.td_segment.error_list[l_worker->error_ix]];
 l_b_key_data  = l_worker->key_data; 

 qsort(g_a_target.worker[l_worker->id].key_data,
       g_a_target.worker[l_worker->id].key_rows,
       sizeof(key_data_t),    
       pkey_cmp);

 for(i = 0; i < g_b_target.worker[l_worker->id].key_rows && gv.td_error_count < gv.td_max_errors; i++)
 {
    l_key_data.pk_data = l_b_key_data->pk_data;

    if (bsearch(&l_key_data,
                g_a_target.worker[l_worker->id].key_data, 
                g_a_target.worker[l_worker->id].key_rows,
                sizeof(key_data_t), 
                pkey_cmp) != NULL)
    {
       l_b_key_data->ok = OK;
    }
    else 
    {
       l_b_key_data->ok = NOT_FOUND;
       l_error_block->b_not_found++;
       td_report(B_TARGET, l_worker, l_b_key_data->pk_data, NULL);
    }
   
    l_b_key_data++;
 }
    
WTRACE_OUT(0)

  pthread_exit(NULL);
}

/*
   compare a and b primary keys 
*/
static int32_t pkey_cmp(const void *p_1, const void *p_2)
{
 key_data_t *l_a_key_data = (key_data_t *)p_1;
 key_data_t *l_b_key_data = (key_data_t *)p_2;
 char *l_cptr;
 int32_t l_len;
 int32_t l_rc;

 if ((l_cptr = strchr(l_a_key_data->pk_data, GROUP_SEP)) != NULL)
 {
    l_len = (int32_t) (l_cptr - l_a_key_data->pk_data);
    l_rc = memcmp(l_a_key_data->pk_data, l_b_key_data->pk_data, l_len);
 }
 else
 {
   bail(EX_SOFTWARE, "pkey_cmp failed - pkey data separator not found '%s' '%s'", 
        l_a_key_data->pk_data, l_b_key_data->pk_data);
 }

 return(l_rc);
}
