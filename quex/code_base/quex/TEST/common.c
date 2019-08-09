#include "common.h"
#include "ut/tiny_stdlib.i"
#include "support/C/hwut_unit.h"

static char self_memory[65536];

void*      (aux_p[10]) = { 0 };
size_t     (aux_size[10]) = { 0 };
ptrdiff_t  aux_count_n;

void region_check();

uint32_t random_lehmer(uint32_t *s)
{
    return *s = ((uint64_t)(*s) * 279470273u) % 0xfffffffb;
}

ptrdiff_t pick_random_pointer(bool NullF) {
    /* Not max. efficient, not safe to succeed, but platform independent and does the job ...*/
    uint64_t  r;
    uint32_t  i = 531;
    ptrdiff_t TryN=100;
    uint64_t  N = (uint64_t)(sizeof(aux_p)/sizeof(void*));

    for(r=0;r<TryN;++r) {
        i = random_lehmer(&i) % N;
        if(NullF) { if(aux_p[(ptrdiff_t)i] == NULL) return (ptrdiff_t)i; }
        else      { if(aux_p[(ptrdiff_t)i] != NULL) return (ptrdiff_t)i; }
    }
    return -1;
}

void clean_pointer_array()
{
    int i;
    for(i=0; i<sizeof(aux_p)/sizeof(void*); ++i) {
        if(aux_p[i]) { quex_free(aux_p[i]); aux_p[i] = NULL; }
    }
}

void INIT(int block_n) {
    errno = 0;
    printf("setup %i blocks     -> ", block_n);
    clean_pointer_array();
    quex_stdlib_init(self_memory, quex_MemoryGranularity*block_n);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    ++aux_count_n;
}
void MALLOC(int pointer_i, int block_n) {
    errno = 0;
    aux_p[pointer_i] = quex_malloc(block_n*quex_MemoryGranularity);
    if( aux_p[pointer_i] ) aux_size[pointer_i] = block_n * quex_MemoryGranularity;
    printf("alloc p%i, size=%i   -> ", pointer_i, block_n);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    region_check();
}
void REALLOC(int pointer_i, int block_n) {
    errno = 0;
    void* result = quex_realloc(aux_p[pointer_i], block_n*quex_MemoryGranularity);
    if( result ) aux_p[pointer_i] = result;
    if( result ) aux_size[pointer_i] = block_n * quex_MemoryGranularity;
    printf("realloc p%i, size=%i -> ", pointer_i, block_n);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    region_check();
}
void FREE(int pointer_i) {
    errno = 0;
    aux_size[pointer_i] = 0;
    quex_free(aux_p[pointer_i]);
    aux_p[pointer_i] = NULL;
    printf("free  p%i           -> ", pointer_i);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    region_check();
}

void region_check()
{
    uint64_t  N = (uint64_t)(sizeof(aux_p)/sizeof(void*));
    ptrdiff_t i,k;
    ++aux_count_n;
    /* fill one region after the other from front to back. */
    for(i=0; i<N; ++i) { if( aux_p[i] ) { quex_memset(aux_p[i], '1' + i, aux_size[i]); } }
    /* check whether content remained (would fail in case of overlap). */
    for(i=0; i<N; ++i) { 
        if( aux_p[i] ) {
            for(k=0;k<aux_size[i];++k) hwut_verify(((const char*)(aux_p[i]))[k] == '1' + i);
        } 
    }
    /* fill one region after the other from back to front. */
    for(i=N; i>=0; --i) { if( aux_p[i] ) { quex_memset(aux_p[i], 'a' + i, aux_size[i]); } }
    /* check whether content remained (would fail in case of overlap). */
    for(i=0; i<N; ++i) { 
        if( aux_p[i] ) {
            for(k=0;k<aux_size[i];++k) hwut_verify(((const char*)(aux_p[i]))[k] == 'a' + i);
        } 
    }
}
