#include "botw/teardown.h"

extern "C" void fn_03a9a0d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a9a0e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_1036555c[];

extern "C" void fn_03a90c4c(void* object, unsigned flags);

extern "C" void fn_03a9a0fc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1036555c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a90c4c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_03a9a16c(void* p) { return (char*)p + 124; }

extern "C" int fn_03a9a184(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_03a9a190(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a9a1a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a9a284(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a9a298(void* p) { return true; }

extern "C" bool fn_03a9a2a0(void* p) { return true; }

extern "C" void* fn_03a9a2e8(void* p) { return (char*)p + 64; }
