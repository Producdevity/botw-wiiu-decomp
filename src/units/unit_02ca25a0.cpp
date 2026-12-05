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

extern "C" void fn_02ca170c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02ca1768(const unsigned char*) { return false; }

extern "C" int data_101d1ee0;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02ca1774(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101d1ee0;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(40);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
        *(unsigned*)((char*)member + 28) = 0;
        *(unsigned*)((char*)member + 32) = 0;
        *(unsigned*)((char*)member + 36) = 0;
    }
    return storage;
}

extern "C" bool fn_02ca27c8(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02ca27d4(void* p) { return false; }

extern "C" bool fn_02ca27dc(void* p) { return false; }

extern "C" bool fn_02ca27e4(void* p) { return true; }

extern "C" bool fn_02ca27ec(void* p) { return true; }

extern "C" bool fn_02ca27f4(void* p) { return false; }

extern "C" bool fn_02ca27fc(void* p) { return false; }

extern "C" bool fn_02ca2804(void* p) { return true; }

extern "C" void* fn_02ca2810(void*, void*) { return 0; }

extern "C" int fn_02ca2818(const void*) { return 0; }

extern "C" bool fn_02ca2820(void* p) { return true; }

extern "C" void* fn_02ca2828(const void*) { return 0; }

extern "C" bool fn_02ca2830(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca2844(void*) {}

extern "C" void* fn_02ca2848(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca2850(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff6c, data_1049100c, data_101d1da8, Pointer,
                            data_1048999c, data_104899a0, data_101d1d98, Pointer, data_10487130,
                            data_10487158, data_101d1d88, Token, data_10485ed4, data_10486d3c,
                            data_101d1d78, Token, data_10485ed0, data_10486d38, data_101d1d68);

extern "C" bool fn_02ca2858(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
