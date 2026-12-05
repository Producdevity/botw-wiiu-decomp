#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03551830(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03551908(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03551910(void* p) { return false; }

extern "C" bool fn_03551918(void* p) { return false; }

extern "C" bool fn_035519bc(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" unsigned fn_03551d14(void* p) { return *(unsigned*)((char*)p + 308); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048f114, data_10494238, data_102e0fc0, Pointer,
                            data_1048f110, data_104941d8, data_102e0fb0, Pointer, data_10486c80,
                            data_104912b4, data_102e0fa0, Pointer, data_10486c7c, data_104912b0,
                            data_102e0f90);

extern "C" bool fn_03551ee0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
