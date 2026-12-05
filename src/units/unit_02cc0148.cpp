#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cbfdf0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cbfe44(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02cbfe4c(void* storage) {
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

extern "C" unsigned char data_101d5ee4[];

extern "C" void* fn_02cbfe8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d5ee4;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" unsigned char data_101d5ec0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cc0108(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d5ec0;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02cc0370(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cc037c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cc0388(void*) { return false; }

extern "C" bool fn_02cc0390(void*) { return false; }

extern "C" bool fn_02cc0398(void* p) { return true; }

extern "C" bool fn_02cc03a0(void*, void*) { return true; }

extern "C" bool fn_02cc03a8(void* p) { return false; }

extern "C" bool fn_02cc03b0(void* p) { return false; }

extern "C" bool fn_02cc03b8(void*) { return true; }

extern "C" void fn_02cc03c0(void*) {}

extern "C" void* fn_02cc03c4(void*, void*) { return 0; }

extern "C" int fn_02cc03cc(const void*) { return 0; }

extern "C" bool fn_02cc03d4(void*, void*, void*) { return true; }

extern "C" void* fn_02cc03dc(const void*) { return 0; }

extern "C" bool fn_02cc03e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cc03f8(void*) {}

extern "C" void* fn_02cc03fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cc0404(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffd4, data_10491074, data_101d5e8c, Pointer,
                            data_1048999c, data_104899a0, data_101d5e7c, Pointer, data_10487130,
                            data_10487158, data_101d5e6c, Token, data_10485ed4, data_10486d3c,
                            data_101d5e5c, Token, data_10485ed0, data_10486d38, data_101d5e4c);

extern "C" bool fn_02cc040c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
