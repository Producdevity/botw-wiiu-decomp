#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9ff4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c9ffa0(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c9ffa8(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_02c6430c(void* storage, const void* arg);

extern "C" void* fn_0378c550(void* context);

extern "C" unsigned char data_101d192c[];

extern "C" void* fn_02c9ffe8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d192c;
    fn_0378c550((char*)storage + 20);
    return storage;
}

extern "C" bool fn_02ca057c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca0588(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca0594(void* p) { return false; }

extern "C" bool fn_02ca059c(void* p) { return false; }

extern "C" bool fn_02ca05a4(void* p) { return true; }

extern "C" bool fn_02ca05ac(void* p) { return true; }

extern "C" bool fn_02ca05b8(void* p) { return false; }

extern "C" bool fn_02ca05c0(void* p) { return false; }

extern "C" bool fn_02ca05c8(void* p) { return true; }

extern "C" void* fn_02ca05d4(void*, void*) { return 0; }

extern "C" int fn_02ca05dc(const void*) { return 0; }

extern "C" bool fn_02ca05e4(void* p) { return true; }

extern "C" void* fn_02ca05ec(const void*) { return 0; }

extern "C" bool fn_02ca05f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca0608(void*) {}

extern "C" void* fn_02ca060c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca0614(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff60, data_10491000, data_101d18fc, Pointer,
                            data_1048999c, data_104899a0, data_101d18ec, Pointer, data_10487130,
                            data_10487158, data_101d18cc, Token, data_10485ed4, data_10486d3c,
                            data_101d18bc, Token, data_10485ed0, data_10486d38, data_101d18ac);

extern "C" bool fn_02ca061c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
