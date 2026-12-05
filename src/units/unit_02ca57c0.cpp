#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca4ce0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca4d34(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d2728[];

extern "C" void* fn_02ca4d3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d2728;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_02ca59e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02ca5a2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca5a38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca5a44(void*) { return false; }

extern "C" bool fn_02ca5a4c(void*) { return false; }

extern "C" bool fn_02ca5a54(void* p) { return true; }

extern "C" bool fn_02ca5a5c(void*, void*) { return true; }

extern "C" bool fn_02ca5a64(void* p) { return false; }

extern "C" bool fn_02ca5a6c(void* p) { return false; }

extern "C" bool fn_02ca5a74(void*) { return true; }

extern "C" void fn_02ca5a7c(void*) {}

extern "C" void* fn_02ca5a80(void*, void*) { return 0; }

extern "C" int fn_02ca5a88(const void*) { return 0; }

extern "C" bool fn_02ca5a90(void*, void*, void*) { return true; }

extern "C" void* fn_02ca5a98(const void*) { return 0; }

extern "C" bool fn_02ca5aa0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca5ab4(void*) {}

extern "C" void* fn_02ca5ab8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca5c50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff84, data_10491024, data_101d269c, Pointer,
                            data_1048999c, data_104899a0, data_101d268c, Pointer, data_10487130,
                            data_10487158, data_101d267c, Token, data_10485ed4, data_10486d3c,
                            data_101d266c, Token, data_10485ed0, data_10486d38, data_101d265c);

extern "C" bool fn_02ca5c58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
