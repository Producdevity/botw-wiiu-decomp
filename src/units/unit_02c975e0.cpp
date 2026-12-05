#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c96524(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c96578(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d05f4[];

extern "C" void* fn_02c96580(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d05f4;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_02c97808(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02c9784c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c97858(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c97864(void*) { return false; }

extern "C" bool fn_02c9786c(void*) { return false; }

extern "C" bool fn_02c97874(void* p) { return true; }

extern "C" bool fn_02c9787c(void*, void*) { return true; }

extern "C" bool fn_02c97884(void* p) { return false; }

extern "C" bool fn_02c9788c(void* p) { return false; }

extern "C" bool fn_02c97894(void*) { return true; }

extern "C" void fn_02c9789c(void*) {}

extern "C" void* fn_02c978a0(void*, void*) { return 0; }

extern "C" int fn_02c978a8(const void*) { return 0; }

extern "C" bool fn_02c978b0(void*, void*, void*) { return true; }

extern "C" void* fn_02c978b8(const void*) { return 0; }

extern "C" bool fn_02c978c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c978d4(void*) {}

extern "C" void* fn_02c978d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c97a70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff3c, data_10490fdc, data_101d04ec, Pointer,
                            data_1048999c, data_104899a0, data_101d04dc, Pointer, data_10487130,
                            data_10487158, data_101d049c, Token, data_10485ed4, data_10486d3c,
                            data_101d048c, Token, data_10485ed0, data_10486d38, data_101d047c);

extern "C" bool fn_02c97a78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
