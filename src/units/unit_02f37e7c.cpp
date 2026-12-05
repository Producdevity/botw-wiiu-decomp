#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02f37210(void* context);

extern "C" void fn_02f37260(void* context);

extern "C" void fn_02f37894(void* context) {
    __schedule_barrier();
    fn_02f37210(context);
    fn_02f37260(context);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_02f372a4(void*, void*);

extern "C" unsigned char data_1022a734[];

extern "C" void fn_02f37ef4(void* self, int flags) {
    unsigned char* vtable = data_1022a734;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_02f372a4(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02f37f54(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104866a8, data_10491fdc, data_1022a524, Pointer,
                            data_10485f08, data_1048b0d8, data_1022a514, Pointer, data_10485eec,
                            data_104868ec, data_1022a504, Pointer, data_10485ee8, data_10486a8c,
                            data_1022a4f4);

extern "C" bool fn_02f37f5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_02f38058(void* p) { return 8192; }
