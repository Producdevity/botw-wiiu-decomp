#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102afe70[];

extern "C" const unsigned char data_102afe80[];

extern "C" const unsigned char data_102afe98[];

extern "C" void fn_03321cc8(void* object, unsigned flags);

extern "C" void fn_03322434(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102afe70;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102afe80;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102afe98;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03321cc8(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_033224ac(void* p) { return true; }

extern "C" bool fn_033224e8(void* p) { return false; }

extern "C" const float data_102af9cc;

extern "C" float fn_0332252c(void* p) { return data_102af9cc; }

extern "C" bool fn_03322538(void* p) { return false; }

extern "C" bool fn_03322540(void* p) { return false; }

extern "C" bool fn_03322550(void* p) { return false; }

extern "C" bool fn_03322558(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104870dc, data_1048b0e0, data_102af9b4, Pointer,
                            data_104870d8, data_1048b0dc, data_102af9a4, Pointer, data_10485cd8,
                            data_10485cdc, data_102af994, Pointer, data_10485cd0, data_10485cd4,
                            data_102af984);

extern "C" bool fn_033226d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned data_1054df0c;

extern "C" float data_1054df10;

extern "C" float data_1054df14;

extern "C" unsigned data_1054df18;

extern "C" const float data_102afef4;

extern "C" const float data_102afef8;

extern "C" void fn_03322938() {
    data_1054df0c = 0;
    data_1054df10 = data_102afef4;
    data_1054df14 = data_102afef8;
    data_1054df18 = 0x8004efu;
}
