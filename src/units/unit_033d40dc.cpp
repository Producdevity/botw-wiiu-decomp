#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_102bcf04[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_039794d0(void*, int);

extern "C" void fn_03ae44f4(void*, int);

extern "C" void fn_033d3d80(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 16)) = data_102bcf04;
        fn_03ae44f4((char*)object + 3016, 2);
        fn_03ae44f4((char*)object + 2948, 2);
        fn_039794d0(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_033d41b8(void* p) { return false; }

extern "C" bool fn_033d41c0(void* p) { return false; }

extern "C" bool fn_033d41c8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490b38, data_10490d14, data_102bcd98, Token,
                            data_10490b2c, data_10490b64, data_102bcd58, Token, data_10489478,
                            data_10490b60, data_102bcd48);

extern "C" bool fn_033d41d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
