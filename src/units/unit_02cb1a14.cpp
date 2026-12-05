#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cb176c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cb17c0(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d4400[];

extern "C" void* fn_02cb17c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d4400;
    return storage;
}

extern "C" void fn_02cb182c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02cb1a0c(void*, void*) { return true; }

extern "C" bool fn_02cb1c3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cb1c48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cb1c54(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02cb1c60(void*) { return false; }

extern "C" bool fn_02cb1c68(void*) { return false; }

extern "C" bool fn_02cb1c74(void* p) { return false; }

extern "C" bool fn_02cb1c7c(void* p) { return false; }

extern "C" bool fn_02cb1c84(void*) { return true; }

extern "C" void fn_02cb1c8c(void*) {}

extern "C" void* fn_02cb1c90(void*, void*) { return 0; }

extern "C" int fn_02cb1c98(const void*) { return 0; }

extern "C" bool fn_02cb1ca0(void*, void*, void*) { return true; }

extern "C" void* fn_02cb1ca8(const void*) { return 0; }

extern "C" bool fn_02cb1cb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb1cc4(void*) {}

extern "C" void* fn_02cb1cc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb1cd0(void*, const void*) { return true; }

extern "C" void fn_02cb1cdc(void*) {}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffb4, data_10491054, data_101d43dc, Pointer,
                            data_1048999c, data_104899a0, data_101d43cc, Pointer, data_10487130,
                            data_10487158, data_101d438c, Token, data_10485ed4, data_10486d3c,
                            data_101d437c, Token, data_10485ed0, data_10486d38, data_101d436c);

extern "C" bool fn_02cb1ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
