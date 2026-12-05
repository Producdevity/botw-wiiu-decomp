#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cac728(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cac77c(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02cac784(void* storage) {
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

extern "C" unsigned char data_101d3978[];

extern "C" void* fn_02cac7c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d3978;
    return storage;
}

extern "C" bool fn_02cad62c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cad638(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cad644(void*) { return false; }

extern "C" bool fn_02cad64c(void*) { return false; }

extern "C" bool fn_02cad654(void* p) { return true; }

extern "C" bool fn_02cad65c(void*, void*) { return true; }

extern "C" bool fn_02cad668(void* p) { return false; }

extern "C" bool fn_02cad670(void* p) { return false; }

extern "C" bool fn_02cad678(void*) { return true; }

extern "C" void fn_02cad680(void*) {}

extern "C" void* fn_02cad684(void*, void*) { return 0; }

extern "C" int fn_02cad68c(const void*) { return 0; }

extern "C" bool fn_02cad694(void*, void*, void*) { return true; }

extern "C" void* fn_02cad69c(const void*) { return 0; }

extern "C" bool fn_02cad6a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cad6b8(void*) {}

extern "C" void* fn_02cad6bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cad6c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffa4, data_10491044, data_101d3924, Pointer,
                            data_1048999c, data_104899a0, data_101d3914, Pointer, data_10487130,
                            data_10487158, data_101d3904, Token, data_10485ed4, data_10486d3c,
                            data_101d38f4, Token, data_10485ed0, data_10486d38, data_101d38e4);

extern "C" bool fn_02cad6cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
