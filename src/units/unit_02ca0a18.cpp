#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x14));
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02ca075c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02ca07b8(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d1aa8[];

extern "C" void* fn_02ca07c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d1aa8;
    return storage;
}

extern "C" bool fn_02ca0c40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca0c4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca0c58(void*) { return false; }

extern "C" bool fn_02ca0c60(void*) { return false; }

extern "C" bool fn_02ca0c68(void* p) { return true; }

extern "C" bool fn_02ca0c70(void*, void*) { return true; }

extern "C" bool fn_02ca0c7c(void* p) { return false; }

extern "C" bool fn_02ca0c84(void* p) { return false; }

extern "C" bool fn_02ca0c8c(void*) { return true; }

extern "C" void fn_02ca0c94(void*) {}

extern "C" void* fn_02ca0c98(void*, void*) { return 0; }

extern "C" int fn_02ca0ca0(const void*) { return 0; }

extern "C" bool fn_02ca0ca8(void*, void*, void*) { return true; }

extern "C" void* fn_02ca0cb0(const void*) { return 0; }

extern "C" bool fn_02ca0cb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca0ccc(void*) {}

extern "C" void* fn_02ca0cd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca0cd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff64, data_10491004, data_101d1a74, Pointer,
                            data_1048999c, data_104899a0, data_101d1a64, Pointer, data_10487130,
                            data_10487158, data_101d1a54, Token, data_10485ed4, data_10486d3c,
                            data_101d1a44, Token, data_10485ed0, data_10486d38, data_101d1a34);

extern "C" bool fn_02ca0ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
