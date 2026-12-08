#ifndef _H_TD_BLOCKS
#define _H_TD_BLOCKS

#define TD_HASH_SZ          (64+1)   // length of block hash value

typedef struct                       
{
  char a_hash[TD_HASH_SZ];           // a hash                   
  char b_hash[TD_HASH_SZ];           // b hash        
  char *end_key;                     // block end key
  char *start_key;                   // block start key
  int32_t a_block_rows;              // a row count
  int32_t a_not_found;               // exists in a not b
  int32_t b_block_rows;              // b row count
  int32_t b_not_found;               // exists in b not a
  int32_t errors;                    // error count
  int32_t id;                        // block id
  int32_t not_ok;                    // fail count
  int32_t ok;                        // success count
} block_t;

typedef struct
{
  block_t *block;                    // array of blocks
  int32_t num_blocks;                // size of block list
  int32_t cpus;                      // initial number of cpus per target
  int32_t num_error_blocks;          // error block count
  int32_t *error_list;               // error block ids
  int32_t segments;                  // additional cpu sweeps
} td_array_t;                    

extern void create_blocks(void);
extern void create_td_array(void);
extern void get_error_blocks(int32_t p_first_block, 
                             int32_t p_last_block);
extern void get_small_table_error_blocks(int32_t p_first_block, 
                                         int32_t p_last_block);
void reset_td_array(void);
extern void free_td_array(void);
#endif
