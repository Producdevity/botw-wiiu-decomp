#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_101ee8b4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_039794d0(void*, int);

extern "C" void fn_03ae44f4(void*, int);

extern "C" void fn_02de6180(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 16)) = data_101ee8b4;
        fn_03ae44f4((char*)object + 2948, 2);
        fn_039794d0(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02de62f8(void* p) { return false; }

extern "C" bool fn_02de6300(void* p) { return false; }

extern "C" bool fn_02de6308(void* p) { return false; }

extern "C" bool fn_02de6320(void* p) { return (*(unsigned short*)((char*)p + 2456) >> 1) & 1; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490b44, data_10490b48, data_101ee7a4, Token,
                            data_10490b2c, data_10490b64, data_101ee764, Token, data_10489478,
                            data_10490b60, data_101ee754);

extern "C" bool fn_02de632c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_02de63e8(void* p) { return 2; }

extern "C" void fn_02de652c(void* p, unsigned char v) { *((unsigned char*)p + 16) = v; }

extern "C" void fn_02de6580(int a0, int a1) {}

extern "C" void fn_02de6584(void* p, unsigned char v) { *((unsigned char*)p + 17) = v; }

extern "C" unsigned char fn_02de658c(void* p) { return *((unsigned char*)p + 19); }

extern "C" unsigned char fn_02de6594(void* p) { return *((unsigned char*)p + 20); }

extern "C" void fn_02de659c(void* p, unsigned char v) { *((unsigned char*)p + 20) = v; }
