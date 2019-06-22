/* PURPOSE: 'Testing ByteLoader_OSAL' on memory ownership assignments (in C++)
 *
 * Memory ownership decides whether the lexical analyzer can de-allocate an 
 * object if it is no longer required. Dependent on the construction type,
 * memory ownership shall be different.
 *
 * Only those ByteLoader objects which are constructed by "*_new" functions
 * are supposed to be owned by the lexical analyzer. Further, when a ByteLoader
 * is generated from a file name, the automatically generated file handle must
 * be owned by the lexical analyzer.
 *
 * This test needs to be executed in a 'valgrind-monitored' environment, so that
 * possible memory leaks are observed.
 *
 * AUTHOR: Frank-Rene Schaefer, License MIT.                                  */
#include <basic_functionality.h>
#include "test_cpp/lib/quex/byte_loader/ByteLoader_OSAL"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_OSAL.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>

int
main(int argc, char** argv)
{
    char* test_file_name = (char*)"/myDrive/test.txt";
    char* ramdev         = (char*)"/ramdev0";
    char* volume         = (char*)"RAM";
    char* drive          = (char*)"/myDrive";
    hwut_info("ByteLoader_OSAL: Memory ownership (in C++);\n"
              "CHOICES: file-descriptor, file-name;");

    hwut_verify(OS_SUCCESS == OS_mkfs(0,ramdev,volume,512,200));
    hwut_verify(OS_SUCCESS == OS_mount(ramdev, drive));


    hwut_if_choice("file-descriptor") {
        int                   fd1 = OS_open(test_file_name, OS_READ_ONLY, 0x644);
        int                   fd2 = OS_open(test_file_name, OS_READ_ONLY, 0x644);
        int                   fd3 = OS_open(test_file_name, OS_READ_ONLY, 0x644);
        int                   fd4 = OS_open(test_file_name, OS_READ_ONLY, 0x644);
        int                   fd5 = OS_open(test_file_name, OS_READ_ONLY, 0x644);
        quex::ByteLoader*     me = quex::ByteLoader_OSAL_new(fd1);
        quex::ByteLoader*     newed = new quex::ByteLoader_OSAL(fd2);
        quex::ByteLoader_OSAL local(fd3);
        uint8_t               chunk[sizeof(quex::ByteLoader_OSAL)];
        uint8_t               constructed[sizeof(quex::ByteLoader_OSAL)];

        new (&chunk[0]) quex::ByteLoader_OSAL(fd4);
        quex::ByteLoader_OSAL_construct((quex::ByteLoader_OSAL*)&constructed[0], fd5);

        check_memory_ownership("from OSAL*", 
                               me,
                               (quex::ByteLoader_OSAL*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader_OSAL*)&chunk[0]);
        quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
        delete newed;
    }

    hwut_if_choice("file-name") {
        quex::ByteLoader*     me2nd = quex::ByteLoader_OSAL_new_from_file_name(test_file_name);
        quex::ByteLoader*     newed2nd = new quex::ByteLoader_OSAL(test_file_name);
        quex::ByteLoader_OSAL local2nd(test_file_name);
        uint8_t               chunk2nd[sizeof(quex::ByteLoader_OSAL)];
        uint8_t               constructed2nd[sizeof(quex::ByteLoader_OSAL)];

        new (&chunk2nd[0]) quex::ByteLoader_OSAL(test_file_name);
        quex::ByteLoader_OSAL_construct_from_file_name((quex::ByteLoader_OSAL*)&constructed2nd[0], test_file_name);

        hwut_verify(quex::ByteLoader_OSAL_new_from_file_name((const char*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from file name", 
                               me2nd,
                               (quex::ByteLoader_OSAL*)&constructed2nd[0], 
                               newed2nd, &local2nd, 
                               (quex::ByteLoader_OSAL*)&chunk2nd[0]);
        quex::MemoryManager_free(me2nd, E_MemoryObjectType_BYTE_LOADER);
        delete newed2nd;
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

