#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_03b4c64c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* data_1047ee70;

extern "C" void* data_1047ee6c;

extern "C" void fn_03b4cb44() {
    if (data_1047ee70) {
        void* p = data_1047ee70;
        data_1047ee70 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047ee6c) {
            void* q = data_1047ee6c;
            (*(void (**)(void*, int))(*(char**)q + 20))(q, 3);
        }
        data_1047ee6c = 0;
    }
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_03b4cc28(unsigned* destination, unsigned value) { *destination = value; }

typedef int s32;

extern "C" void fn_0308eacc(void*, int, void*, int);

extern "C" void fn_03b4ce78(s32 address, s32 first_count, s32 second_count, void* context) {
    if (first_count > 0) {
        fn_0308eacc((void*)(address + 0x10), first_count, context, 4);
        fn_0308eacc((void*)(address + 0x1C), first_count, context, 4);
    }
    if (second_count > 0) {
        fn_0308eacc((void*)(address + 0x28), second_count, context, 4);
        fn_0308eacc((void*)(address + 0x34), second_count, context, 4);
    }
}

extern "C" void fn_03b4cf20(void* object) {
    *(int*)((char*)object + 40) = 0;
    *(int*)((char*)object + 52) = 0;
}
