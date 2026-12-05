#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c992f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c9934c(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c99354(void* storage) {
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

extern "C" unsigned char data_101d0c88[];

extern "C" void* fn_02c99394(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d0c88;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_02c99400(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02c9948c(void*, void*) { return true; }

extern "C" unsigned char data_101d0c6c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02c99494(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d0c6c;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c996fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c99708(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c99714(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c99720(void*) { return false; }

extern "C" bool fn_02c99728(void*) { return false; }

extern "C" bool fn_02c99730(void* p) { return false; }

extern "C" bool fn_02c99738(void* p) { return false; }

extern "C" bool fn_02c99740(void*) { return true; }

extern "C" void fn_02c99748(void*) {}

extern "C" void* fn_02c9974c(void*, void*) { return 0; }

extern "C" int fn_02c99754(const void*) { return 0; }

extern "C" bool fn_02c9975c(void*, void*, void*) { return true; }

extern "C" void* fn_02c99764(const void*) { return 0; }

extern "C" bool fn_02c9976c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c99780(void*) {}

extern "C" void* fn_02c99784(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9978c(void*, const void*) { return true; }

extern "C" void fn_02c99798(void*) {}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff48, data_10490fe8, data_101d0c5c, Pointer,
                            data_1048999c, data_104899a0, data_101d0c4c, Pointer, data_10487130,
                            data_10487158, data_101d0c3c, Token, data_10485ed4, data_10486d3c,
                            data_101d0c2c, Token, data_10485ed0, data_10486d38, data_101d0c1c);

extern "C" bool fn_02c9979c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
