#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c781f4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c78248(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c78250(void* storage) {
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

extern "C" unsigned char data_101cbf74[];

extern "C" void* fn_02c78290(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101cbf74;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 1;
    return storage;
}

extern "C" unsigned char data_101cbf58[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c79f0c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cbf58;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c7a8f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c7a904(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7a910(void*) { return false; }

extern "C" bool fn_02c7a918(void*) { return false; }

extern "C" bool fn_02c7a920(void* p) { return true; }

extern "C" bool fn_02c7a928(void*, void*) { return true; }

extern "C" bool fn_02c7a930(void* p) { return false; }

extern "C" bool fn_02c7a938(void* p) { return false; }

extern "C" bool fn_02c7a940(void*) { return true; }

extern "C" void fn_02c7a948(void*) {}

extern "C" void* fn_02c7a94c(void*, void*) { return 0; }

extern "C" int fn_02c7a954(const void*) { return 0; }

extern "C" bool fn_02c7a95c(void*, void*, void*) { return true; }

extern "C" void* fn_02c7a964(const void*) { return 0; }

extern "C" bool fn_02c7a96c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c7a980(void*) {}

extern "C" void* fn_02c7a984(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c7a98c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048feb4, data_10490f30, data_101cbc7c, Pointer,
                            data_1048999c, data_104899a0, data_101cbc6c, Pointer, data_10487130,
                            data_10487158, data_101cbc2c, Token, data_10485ed4, data_10486d3c,
                            data_101cbc1c, Token, data_10485ed0, data_10486d38, data_101cbc0c);

extern "C" bool fn_02c7a994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
