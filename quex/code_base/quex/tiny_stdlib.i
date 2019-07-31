#ifndef QUEX_INCLUDE_GUARD__QUEX__TINY_STDLIB_I
#define QUEX_INCLUDE_GUARD__QUEX__TINY_STDLIB_I

$$INC: quex/types.h$$

#ifdef     QUEXLIB_SETTING_MEMORY_ALLOCATION_POOL_BLOCK_N_EXT
#   define QUEXLIB_SETTING_MEMORY_ALLOCATION_POOL_BLOCK_N   QUEXLIB_SETTING_MEMORY_ALLOCATION_POOL_BLOCK_N_EXT
#else
#   define QUEXLIB_SETTING_MEMORY_ALLOCATION_POOL_BLOCK_N   65536
#endif

#pragma message  "malloc.h needs to be removed"
#ifdef __cplusplus
extern "C" {
#include <malloc.h>
}
#else
#include <malloc.h>
#endif

QUEX_NAMESPACE_QUEX_STDLIB_OPEN

void QUEX_STD(memcpy)(void* destination, const void* source, size_t size)
/* Default memory copy, if standard library is not available. There is no
 * claim that this is an optimal solution of any kind.                        */
{
    const char* read_it  = (const char*)source;
    char*       write_it = (char*)destination;
    const char* End      = &read_it[size];
    for(; read_it != End ; ++read_it, ++write_it) {
        *write_it = *read_it;
    }
}

void* QUEX_STD(memset)(void *memory, int c, size_t size)
{
    char*       it  = (char*)memory;
    const char* End = &it[size];
    for(; it != End ; ++it) *it = (char)c;
    return memory;
}

int QUEX_STD(memcmp)(const void *s1, const void *s2, size_t size)
{
    const char* it1 = (const char*)s1;
    const char* it2 = (const char*)s2;
    const char* End = &it1[size];
    while( it1 != End && *it1 == *it2 ) {
        ++it1; ++it2;
    }
    return *it1 - *it2;
}

int QUEX_STD(strcmp)(const char *s1, const char *s2)
{
    const char* it1 = (const char*)s1;
    const char* it2 = (const char*)s2;
    while( *it1 && *it1 == *it2 ) {
        ++it1; ++it2;
    }
    return *it1 - *it2;
}

char* QUEX_STD(strcpy)(char *destination, const char *source)
{
    const char* read_it = (const char*)source;
    char*       write_it = (char*)destination;
    for(; *read_it ; ++read_it, ++write_it) {
        *write_it = *read_it;
    }
    return destination;
}

size_t QUEX_STD(strlen)(const char *s)
{
    const char* it;
    for(it = s; *s ; ++it);
    return it - s;
}

void QUEX_STD(memmove)(void* destination, const void* source, size_t size)
/* Default memory copy where regions may overlap, if standard library is 
 * not available. There is no claim that this is an optimal solution.         */
{
    const char* read_it        = (const char*)source;
    char*       write_it       = (char*)destination;
    const char* SourceEnd      = &read_it[size];
    char*       DestinationEnd = &write_it[size];

    if( destination < source ) {
        /* Copy from front to back */
        for(; read_it != SourceEnd; ++read_it, ++write_it) {
            *write_it = *read_it;
        }
    }
    else {
        /* Copy from back to front */
        read_it  = SourceEnd;
        write_it = DestinationEnd;
        do {
            --read_it; --write_it; 
            *write_it = *read_it;
        } while( read_it != source );
    }
}

typedef struct self_MemBlock_tag {
    struct self_MemBlock_tag*  previous;
    struct self_MemBlock_tag*  next;
    bool                       free_f;
} self_MemBlock;

typedef struct {
    self_MemBlock*  begin_p;
    self_MemBlock*  end_p;
    struct {
        QUEX_STD(MallocStatistic_calls) calls;
        struct {
            size_t free_n;
            size_t allocated_n;
            size_t allocated_n_watermark;
        } chunks;
    } statistics;
} self_MemPool;

static char          self_MemPool_object[sizeof(self_MemPool)];
static self_MemBlock self_MemPool_memory[QUEXLIB_SETTING_MEMORY_ALLOCATION_POOL_BLOCK_N];

/* Initialization is detected by 'self_pool != 0'                             */
static self_MemPool* self_pool = (self_MemPool*)0;

void
QUEX_STD(stdlib_init)()
/* Initializes the static memory pool manager. This function needs to be called
 * implicitly. Any OS-independent singleton implementation would potentially
 * inhibit problems with racing conditions at program start-up.               */
{
    self_pool = (self_MemPool*)&self_MemPool_object;

    self_pool->begin_p = &self_MemPool_memory[0];
    self_pool->end_p   = &self_MemPool_memory[QUEXLIB_SETTING_MEMORY_ALLOCATION_POOL_BLOCK_N];
    self_pool->begin_p[0].next   = self_pool->end_p;
    self_pool->begin_p[0].free_f = true;
    self_pool->statistics.calls.malloc_n = (size_t)0;
    self_pool->statistics.calls.malloc_failure_n = (size_t)0;
    self_pool->statistics.calls.malloc_search_step_n_average = (size_t)0;
    self_pool->statistics.calls.malloc_search_step_n_watermark = (size_t)0;
    self_pool->statistics.calls.free_n = (size_t)0;
    self_pool->statistics.calls.realloc_n = (size_t)0;
    self_pool->statistics.calls.realloc_failure_n = (size_t)0;
    self_pool->statistics.chunks.free_n = (size_t)0;
    self_pool->statistics.chunks.allocated_n = (size_t)0;
    self_pool->statistics.chunks.allocated_n_watermark = (size_t)0;
}

#define self_MemGranularity      sizeof(self_MemBlock)
#define self_MemByteNToChunkN(N) (((N) % self_MemGranularity == 0) ? (N) / self_MemGranularity \
                                                                   : (N) / self_MemGranularity + 1)

#if 0
static void  self_MemPool_statistic_add(ptrdiff_t AddedChunkN, size_t SearchStepN);
#endif

#include <malloc.h>
void * QUEX_STD(malloc)(size_t size)
{
    return malloc(size);
#if 0
    self_MemBlock*  it     = NULL;
    self_MemBlock*  result = NULL;
    const ptrdiff_t ChunkN = self_MemByteNToChunkN(size);
    size_t          search_step_n = 0;

    ++(self_pool->statistics.calls.malloc_n);
                                  
    /* Find a region that is large enough to deliver 'ChunkN'.                */
    for(it = self_pool->begin_p; it != self_pool->end_p ; ) {
        ++search_step_n;

        if( ! it->free_f ) continue;
        else if( it->next - it - 1 < ChunkN ) continue;

        /* Assumption: Requested size is much greater than the free size.
         * => Take the smaller end, so that the huge part remains in front.
         * => Requests are fulfilled immediately.                             */
        result = &(it->next)[-ChunkN];
        result->next   = it->next;
        result->free_f = true;
        if( result != it ) {
            it->next   = result;
        }
        self_MemPool_statistic_add((ptrdiff_t)ChunkN, search_step_n);
        return (void*)&it[1];
    }

    ++(self_pool->statistics.calls.malloc_failure_n);
    self_MemPool_statistic_add((ptrdiff_t)-1, search_step_n);
    return (void*)NULL;
#endif
}

void QUEX_STD(free)(void *p)
{
    return free(p);
#if 0
    self_MemBlock* it     = &((self_MemBlock*)p)[-1];
    self_MemBlock* previous;

    ++(self_pool->statistics.calls.free_n);

    self_MemPool_statistic_add((ptrdiff_t)(- (it->next - it)), (size_t)0);

    it->free_f = true;

    /* Find the region right before 'it'.                                     */
    if( it == self_pool->begin_p ) {
        previous = NULL;
    }
    else {
        for(previous = self_pool->begin_p; previous->next != it ; previous = previous->next );
    }

    /* Combine with previous and next region if they are free                 */
    if( it->next != self_pool->end_p && it->next->free_f ) {
        it->next = it->next->next;
    }
    if( previous && previous->free_f ) {
        previous->next = it->next;
    }
#endif
}

void* QUEX_STD(realloc)(void *p, size_t size)
{
    return realloc(p, size);
#if 0
    self_MemBlock*  it       = &((self_MemBlock*)p)[-1];
    self_MemBlock*  new_next = NULL;
    const ptrdiff_t ChunkN   = self_MemByteNToChunkN(size);

    ++(self_pool->statistics.calls.realloc_n);

    if( it->next - it - 1 <= ChunkN ) {
        return p;
    }

    /* Free regions are combined upon 'free'.
     * if 'it->free_f == true' => 'it->next->free_f == false' or next == end.
     * => No need to iterate to combine multiple segments!                    */
    if(    it->next == self_pool->end_p 
        || it->next->free_f == false
        || it->next->next - it - 1 < ChunkN ) {

        ++(self_pool->statistics.calls.realloc_failure_n);
        QUEX_STD(free)(p);
        return QUEX_STD(malloc)(size);
    }

    /* Combine with the immediately following region */
    new_next = &it[ChunkN];
    if( new_next != it->next->next ) {
        new_next->next   = it->next->next;
        new_next->free_f = true;
    }
    it->next   = new_next;
    it->free_f = false;
    self_MemPool_statistic_add((ptrdiff_t)(ChunkN - (new_next - it)), (size_t)0);
    return (void*)&it[1];
#endif
}

void QUEX_STD(MallocStatistic_get)(QUEX_STD(MallocStatistic)* s)
{
    self_MemBlock*                          it;
    QUEX_NAME_LIB(MallocStatistic_regions)* region;
    size_t                                  size;

    s->calls = self_pool->statistics.calls;

    s->granularity_in_byte        = self_MemGranularity;
    s->allocated_byte_n           = self_MemGranularity * self_pool->statistics.chunks.allocated_n;
    s->allocated_byte_n_watermark = self_MemGranularity * self_pool->statistics.chunks.allocated_n_watermark;
    s->free_byte_n                = sizeof(self_MemPool_memory) - s->allocated_byte_n;

    s->free_regions.largest_size_in_byte = 0;
    s->free_regions.smallest_size_in_byte = SIZE_MAX;
    s->allocated_regions.largest_size_in_byte = 0;
    s->allocated_regions.smallest_size_in_byte = SIZE_MAX;
    for(it=self_pool->begin_p; it != self_pool->end_p; it = it->next ) {
        if( it->free_f ) region = &s->free_regions;      
        else             region = &s->allocated_regions;
        
        size = (size_t)(it->next - it) * self_MemGranularity;
        if( size > region->largest_size_in_byte )  region->largest_size_in_byte = size;
        if( size < region->smallest_size_in_byte ) region->smallest_size_in_byte = size;
    }
}

#if 0
static void 
self_MemPool_statistic_add(ptrdiff_t AddedChunkN, size_t SearchStepN)
{

    self_pool->statistics.chunks.allocated_n += AddedChunkN;
    if( self_pool->statistics.chunks.allocated_n > self_pool->statistics.chunks.allocated_n_watermark ) {
        self_pool->statistics.chunks.allocated_n_watermark = self_pool->statistics.chunks.allocated_n;
    }
    if( SearchStepN ) {
        self_pool->statistics.calls.malloc_search_step_n_average = (self_pool->statistics.calls.malloc_search_step_n_average * self_pool->statistics.calls.malloc_n + SearchStepN) / (self_pool->statistics.calls.malloc_n + 1);
        if( SearchStepN > self_pool->statistics.calls.malloc_search_step_n_watermark ) {
            self_pool->statistics.calls.malloc_search_step_n_watermark = SearchStepN;
        }
    }
}
#endif

QUEX_NAMESPACE_QUEX_STDLIB_CLOSE

#endif /* QUEX_INCLUDE_GUARD__QUEX__TINY_STDLIB_I */
