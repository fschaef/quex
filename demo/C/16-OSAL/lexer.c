#include "tiny/tiny.h"
#include "tiny/lib/quex/byte_loader/ByteLoader_OSAL"
#include "tiny/lib/quex/byte_loader/ByteLoader_OSAL.i"

#include <stdio.h>
#include "common_types.h"
#include "osapi.h"

#define  MY_MAX_LEXEME_SIZE 128

static void task_lexer(void);
static bool task_lexer_pass_token(tiny_Token* token_p);
static void task_token_receiver(void);
static void task_system(void);
static void task_system_memory_statistic();

static uint32 mutex_id, msgq_id;

typedef struct {
    uint32          id;             /* Assigned by 'OS_TaskCreate()' */
    const char*     name;
    osal_task_entry function_p;
    uint32*         stack_p;
    uint32          stack_size; 
    uint32          priority;
} TaskTableEntry;

uint32 task_lexer_stack[1024];
uint32 task_token_receiver_stack[2048];
uint32 task_system_stack[512];

TaskTableEntry task_table[] = {
    { -1, "task_lexer",          task_lexer,          &task_lexer_stack[0],     sizeof(task_lexer_stack) * 4,     101 },
    { -1, "task_token_receiver", task_token_receiver, &task_token_receiver_stack[0],     sizeof(task_token_receiver_stack) * 4,     101 },
    { -1, "task_system",         task_system,         &task_system_stack[0], sizeof(task_system_stack) * 4, 101 },
};

/* ********************** MAIN **************************** */

void OS_Application_Startup(void)
{
    uint32 status;
    TaskTableEntry* task;

    /* Quex's tiny Standard Library implementation cannot be self-initializing
     * due to potential racing conditions. To be independent of scheduler and 
     * mutex implementations, initialization needs to be called explicitly
     * BEFORE ANYTHING ELSE which might call a stdlib function.              */
    quex_stdlib_init(); 
    task_system_memory_statistic();

    OS_API_Init();

    OS_printf("[START] OS_Application_Startup()\n");

    /* File system */
    if     ( OS_SUCCESS != OS_mkfs(0,"/ramdev0","RAM",512,200) ) 
    { OS_printf("Failed 'mkfs' ./ramdev0"); return; }
    else if( OS_SUCCESS != OS_mount("/ramdev0","/myDrive") ) 
    { OS_printf("Failed 'mount' './ramdev0' to 'myDrive'"); return; }

    /* Communication infrastructure. */
    status = OS_QueueCreate(&msgq_id, "token queue", 
                            /* max. number of elements in queue */10, 
                            /* max. sizes of element in queue   */64, 
                            /* flags (ignored)                  */0);
    OS_printf("[%s] message queue (%d)\n", status == OS_SUCCESS ? "OK   " : "FAIL ", (int)msgq_id);

    status = OS_MutSemCreate( &mutex_id, "Mutex", 0);
    OS_printf("[%s] mutex (id=%d)\n", status == OS_SUCCESS ? "OK   " : "FAIL ", (int)mutex_id);

    /* Tasks */
    for(task = &task_table[0]; 
        task != &task_table[sizeof(task_table)/sizeof(TaskTableEntry)]; ++task) {
        status = OS_TaskCreate(&task->id, task->name, task->function_p, task->stack_p, task->stack_size, task->priority, 0);
        OS_printf("[%s] initiated '%s'\n", status == OS_SUCCESS ? "OK   " : "FAIL ", task->name);
    }

    OS_printf("[DONE ] OS_Application_Startup()\n");

    /* TODO: MsgQeue_delete() */
}

/* ********************** TASK 1 **************************** */

static void task_lexer(void)
{
    const char* file_name = "/myDrive/example.txt";

    OS_TaskRegister();
    OS_printf("[START] 'task_lexer'\n");

    tiny_Token*       token_p = 0x0;
    tiny              tlex;
    quex_ByteLoader*  byte_loader = quex_ByteLoader_OSAL_new_from_file_name(file_name);

    tiny_from_ByteLoader(&tlex, byte_loader, /* Converter */NULL);

    while( tlex.error_code == E_Error_None ) {
        tlex.receive(&tlex, &token_p);
        OS_printf("[OK   ] task_lexer: '%s %s'\n", tiny_map_token_id_to_name(token_p->id), (const char*)token_p->text);
        if( ! task_lexer_pass_token(token_p) ) break;

    } 
    tiny_destruct(&tlex);

    // OS_ApplicationShutdown(TRUE);
}

static size_t token_serialize(const tiny_Token* token_p, uint8* buffer, size_t size);
static bool   token_deserialize(uint8* buffer, size_t size, tiny_Token* token_p, size_t max_lexeme_length);

static size_t token_serialize(const tiny_Token* token_p, uint8* buffer, size_t size)
{
    const uint8* r;
    uint8*       w;
    if( size < 5 ) return 0;
    buffer[0] = (token_p->id      ) & 0xFF;
    buffer[1] = (token_p->id >>  8) & 0xFF;
    buffer[2] = (token_p->id >> 16) & 0xFF;
    buffer[3] = (token_p->id >> 24) & 0xFF;

    for(r=&token_p->text[0], w=&buffer[4]; *r && w - buffer != size-1 ; ++r, ++w) *w = *r;

    *w = 0; /* Ensure terminating zero */

    return (size_t)(w - buffer + 1);
}

static bool token_deserialize(uint8* buffer, size_t size, tiny_Token* token_p, size_t max_lexeme_length)
{
    const uint8* r;
    ptrdiff_t    copy_size;
    const uint8* message_end = buffer + size;

    if( size < 5 ) return false;
    token_p->id = buffer[0] + (buffer[1] << 8) + (buffer[2] << 16) + (buffer[3] << 24);

    for(r=&buffer[4]; *r && r != message_end ; ++r);
    copy_size  = r - &buffer[4] + 1;
    copy_size  = size < max_lexeme_length ? size : max_lexeme_length;
    quex_memcpy((void*)token_p->text, &buffer[4], copy_size);
    ((tiny_lexatom_t*)token_p->text)[copy_size-1] = 0; /* Ensure terminating zero */
    return true;
}

static bool task_lexer_pass_token(tiny_Token* token_p)
{
    bool   verdict = false;
    uint8  buffer[128];
    size_t size;

    size = token_serialize(token_p, &buffer[0], 128);

    if ( OS_SUCCESS != OS_MutSemTake(mutex_id) )
    { OS_printf("[FAIL ] task_lexer_pass_token: OS_MutSemTake(id=%d)\n", (int)mutex_id); }

    if ( OS_QueuePut(msgq_id, (void*)&buffer[0], sizeof(buffer), 0) ) 
    { OS_printf("[FAIL ] task_lexer_pass_token: OS_QueuePut(%i)\n", (int)msgq_id); verdict = false; goto EXIT; }

    if( token_p->id == QUEX_TKN_TERMINATION ) 
    { verdict = false; goto EXIT; }

    verdict = true;

EXIT:
    if ( OS_MutSemGive(mutex_id) )
    { OS_printf("[FAIL ] task_lexer_pass_token: OS_MutSemGive(%i)\n", (int)mutex_id); }

    return verdict;
}

static void task_token_receiver(void)
{

    uint8          buffer[128];
    uint32         size;
    tiny_Token     token;
    tiny_lexatom_t text[64];

    token.text = (const tiny_lexatom_t*)&text[0];

    OS_TaskRegister();
    OS_printf("[START] 'task_token_receiver'\n");

    while(1)
    {
        if ( OS_SUCCESS != OS_QueueGet(msgq_id, (void*)&buffer[0], 128, &size, OS_PEND) )
        { OS_printf("[FAIL ] task_token_receiver: OS_QueueGet(%d)\n", (int)msgq_id); }

        token_deserialize(buffer, sizeof(buffer), &token, sizeof(text));

        OS_printf("[OK   ] task_token_receiver: '%s %s'\n", tiny_map_token_id_to_name(token.id), (const char*)token.text);

        OS_TaskDelay(100);
    }  
}

static void task_system(void)
{   
    OS_TaskRegister();
    OS_printf("[START] 'task_system'\n");

    while(1)
    {
        task_system_memory_statistic();
        OS_TaskDelay(1000);
    }
}

static void task_system_memory_statistic()
{
    quex_MallocStatistic  s;

    quex_MallocStatistic_get(&s);
    OS_printf("[     ] memory: { free: %i [byte]; allocated: %i [byte]; watermark: %i [byte]; malloc_call_n: %i; free_call_n: %i; }\n", 
              (int)s.free_byte_n, (int)s.allocated_byte_n, (int)s.allocated_byte_n_watermark, (int)s.calls.malloc_n, (int)s.calls.free_n);
}
