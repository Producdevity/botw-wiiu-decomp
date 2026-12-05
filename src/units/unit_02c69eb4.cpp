#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x18);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02c69d54(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02c69db0(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c9af4[];

extern "C" void* fn_02c69db8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c9af4;
    return storage;
}

extern "C" bool fn_02c6a0dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c6a0e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6a0f4(void*) { return false; }

extern "C" bool fn_02c6a0fc(void*) { return false; }

extern "C" bool fn_02c6a104(void* p) { return true; }

extern "C" bool fn_02c6a10c(void*, void*) { return true; }

extern "C" bool fn_02c6a118(void* p) { return false; }

extern "C" bool fn_02c6a120(void* p) { return false; }

extern "C" bool fn_02c6a128(void*) { return true; }

extern "C" void fn_02c6a130(void*) {}

extern "C" void* fn_02c6a134(void*, void*) { return 0; }

extern "C" int fn_02c6a13c(const void*) { return 0; }

extern "C" bool fn_02c6a144(void*, void*, void*) { return true; }

extern "C" void* fn_02c6a14c(const void*) { return 0; }

extern "C" bool fn_02c6a154(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6a168(void*) {}

extern "C" void* fn_02c6a16c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6a174(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe80, data_10490ef4, data_101c9ac0, Pointer,
                            data_1048999c, data_104899a0, data_101c9ab0, Pointer, data_10487130,
                            data_10487158, data_101c9aa0, Token, data_10485ed4, data_10486d3c,
                            data_101c9a90, Token, data_10485ed0, data_10486d38, data_101c9a80);

extern "C" bool fn_02c6a17c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
