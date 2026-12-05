#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf39c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf3a1c(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02cf3a28(void* storage) {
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

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dc9b0[];

extern "C" void* fn_02cf3a68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dc9b0;
    return storage;
}

extern "C" bool fn_02cf3db4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf3dc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf3dcc(void*) { return false; }

extern "C" bool fn_02cf3dd4(void*) { return false; }

extern "C" bool fn_02cf3ddc(void* p) { return true; }

extern "C" bool fn_02cf3de4(void*, void*) { return true; }

extern "C" bool fn_02cf3dec(void* p) { return false; }

extern "C" bool fn_02cf3df4(void* p) { return false; }

extern "C" bool fn_02cf3dfc(void*) { return true; }

extern "C" void fn_02cf3e04(void*) {}

extern "C" void* fn_02cf3e08(void*, void*) { return 0; }

extern "C" int fn_02cf3e10(const void*) { return 0; }

extern "C" bool fn_02cf3e18(void*, void*, void*) { return true; }

extern "C" void* fn_02cf3e20(const void*) { return 0; }

extern "C" bool fn_02cf3e28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf3e3c(void*) {}

extern "C" void* fn_02cf3e40(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf3e48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900ac, data_10491150, data_101dc97c, Pointer,
                            data_1048999c, data_104899a0, data_101dc96c, Pointer, data_10487130,
                            data_10487158, data_101dc95c, Token, data_10485ed4, data_10486d3c,
                            data_101dc94c, Token, data_10485ed0, data_10486d38, data_101dc93c);

extern "C" bool fn_02cf3e50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
