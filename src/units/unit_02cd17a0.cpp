#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd0238(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cd028c(const unsigned char*) { return false; }

extern "C" void fn_02cd0294(void*) {}

extern "C" int data_101d7c24;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02cd0298(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101d7c24;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(36);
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
    }
    return storage;
}

struct InferredObject;

extern "C" unsigned int fn_02d82148(const void*);

namespace {
struct EnabledFlagView {
    unsigned char unknown_0[0x12A9];
    unsigned char enabled;
};
} // namespace

extern "C" unsigned char fn_02cd033c(struct InferredObject** handle) {
    int result;

    result = 0;
    if (fn_02d82148(*handle) != 0 && reinterpret_cast<EnabledFlagView*>(*handle)->enabled != 0) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_02cd19c8(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cd19d4(void* p) { return false; }

extern "C" bool fn_02cd19dc(void* p) { return false; }

extern "C" bool fn_02cd19e4(void* p) { return true; }

extern "C" bool fn_02cd19ec(void* p) { return true; }

extern "C" bool fn_02cd19f4(void* p) { return false; }

extern "C" bool fn_02cd19fc(void* p) { return false; }

extern "C" bool fn_02cd1a04(void* p) { return true; }

extern "C" void* fn_02cd1a10(void*, void*) { return 0; }

extern "C" int fn_02cd1a18(const void*) { return 0; }

extern "C" bool fn_02cd1a20(void* p) { return true; }

extern "C" void* fn_02cd1a28(const void*) { return 0; }

extern "C" bool fn_02cd1a30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd1a44(void*) {}

extern "C" void* fn_02cd1a48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd1a50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490004, data_104910a4, data_101d7b28, Pointer,
                            data_1048999c, data_104899a0, data_101d7b18, Pointer, data_10487130,
                            data_10487158, data_101d7ae8, Token, data_10485ed4, data_10486d3c,
                            data_101d7ad8, Token, data_10485ed0, data_10486d38, data_101d7ac8);

extern "C" bool fn_02cd1a58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
