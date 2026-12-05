#include "botw/teardown.h"

extern "C" void fn_03a9b2c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10365cfc[];

extern "C" void fn_03a90c4c(void* object, unsigned flags);

extern "C" void fn_03a9b2dc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10365cfc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a90c4c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_03a9b34c(void* p) { return (char*)p + 124; }

extern "C" int fn_03a9b364(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" bool fn_03a9b40c(void* p) { return true; }

extern "C" bool fn_03a9b414(void* p) { return true; }

extern "C" void* fn_03a9b458(void* p) { return (char*)p + 64; }
