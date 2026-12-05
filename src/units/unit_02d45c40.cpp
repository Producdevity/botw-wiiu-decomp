#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02d44ca4(void* context);

extern "C" void fn_02aedc04(void* context);

extern "C" void fn_02d44d88(void* context) {
    __schedule_barrier();
    fn_02d44ca4(context);
    fn_02aedc04(context);
}

extern "C" bool fn_02d45f7c(void* p) { return true; }

extern "C" unsigned fn_02d45f88(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_02d45f90(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" unsigned fn_02d45f98(void* p) { return *(unsigned*)((char*)p + 52); }

extern "C" unsigned fn_02d45fa0(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" int fn_02d45fd8(void* p) { return 7; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490214, data_10490518, data_101e3f38, Pointer,
                            data_10486254, data_10486510, data_101e3f28, Pointer, data_1048624c,
                            data_104864ac, data_101e3f18, Pointer, data_1048623c, data_104864a8,
                            data_101e3ed0);

extern "C" bool fn_02d45fe0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
