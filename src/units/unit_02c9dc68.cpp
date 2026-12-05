#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9ce98(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c9ceec(const unsigned char*) { return false; }

extern "C" void fn_02c9cef4(void*) {}

extern "C" int data_101d13ac;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02c9cef8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101d13ac;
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

extern "C" void fn_02c9d90c(void* object) {
    char* value = *(char**)object;
    *(int*)(value + 2112) = (*(int*)(value + 2112)) & 0xfffffffd;
}

extern "C" bool fn_02c9de90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02c9ded4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02c9df18(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02c9df24(void* p) { return false; }

extern "C" bool fn_02c9df2c(void* p) { return false; }

extern "C" bool fn_02c9df34(void* p) { return true; }

extern "C" bool fn_02c9df3c(void* p) { return true; }

extern "C" bool fn_02c9df44(void* p) { return false; }

extern "C" bool fn_02c9df4c(void* p) { return false; }

extern "C" bool fn_02c9df54(void* p) { return true; }

extern "C" void* fn_02c9df60(void*, void*) { return 0; }

extern "C" int fn_02c9df68(const void*) { return 0; }

extern "C" bool fn_02c9df70(void* p) { return true; }

extern "C" void* fn_02c9df78(const void*) { return 0; }

extern "C" bool fn_02c9df80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c9df94(void*) {}

extern "C" void* fn_02c9df98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9e2c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff58, data_10490ff8, data_101d12e0, Pointer,
                            data_1048999c, data_104899a0, data_101d12d0, Pointer, data_10487130,
                            data_10487158, data_101d12c0, Token, data_10485ed4, data_10486d3c,
                            data_101d12b0, Token, data_10485ed0, data_10486d38, data_101d12a0);

extern "C" bool fn_02c9e2c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
