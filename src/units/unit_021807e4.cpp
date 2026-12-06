#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10037e64[];

extern "C" void fn_0211bb00(void* object, unsigned flags);

extern "C" void fn_0217fbe0(void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0217fca0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_10037e64;
            (*(const void**)((char*)object + 12)) = table;
        }
        fn_0217fbe0(object);
        fn_0211bb00(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct SignedValueOwner {
    char unknown_0[0x100];
    signed char value_100;
};
} // namespace

extern "C" void fn_0211bd20(void*);

extern "C" int fn_0218018c(void*);

extern "C" void fn_021803cc(void*);

extern "C" void fn_02180440(void* object) {
    fn_0211bd20(object);
    if (fn_0218018c(object) != 0) {
        fn_021803cc(object);
        return;
    }
    static_cast<SignedValueOwner*>(object)->value_100 = -1;
}

extern "C" bool fn_02180a0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02180a18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02180a24(void* p) { return false; }

extern "C" bool fn_02180a2c(void* p) { return false; }

extern "C" bool fn_02180a34(void* p) { return true; }

extern "C" bool fn_02180a3c(void* p) { return false; }

extern "C" bool fn_02180a44(void* p) { return false; }

extern "C" bool fn_02180a4c(void* p) { return true; }

extern "C" void* fn_02180a58(void*, void*) { return 0; }

extern "C" int fn_02180a60(const void*) { return 0; }

extern "C" bool fn_02180a68(void* p) { return true; }

extern "C" void* fn_02180a70(const void*) { return 0; }

extern "C" bool fn_02180a78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02180a8c(void*) {}

extern "C" void* fn_02180a90(const void*, unsigned int) { return 0; }

extern "C" bool fn_02180a98(void*, const void*) { return true; }

extern "C" unsigned fn_02180aa0(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" bool fn_02180aac(void* p) { return *(int*)((char*)p + 140) == 1; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488130, data_10488134, data_10037d48, Pointer,
                            data_1048710c, data_10487110, data_10037d38, Pointer, data_10487104,
                            data_10487108, data_10037d28, Token, data_10485ed4, data_10486d3c,
                            data_10037d08, Token, data_10485ed0, data_10486d38, data_10037cf8);

extern "C" bool fn_02180ac0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
