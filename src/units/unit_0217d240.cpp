#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032c71d4(void*, const void*);

extern "C" unsigned char data_10037624[];

extern "C" void* fn_0217ce0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_032c71d4(storage, a);
    *(const void**)((char*)storage + 12) = data_10037624;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_032c72e0(void* object, unsigned flags);

extern "C" void fn_0217ce78(void* object, unsigned flags) {
    teardown::destroy<fn_032c72e0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_030ea11c(void*, void*, void*);

extern "C" void fn_032c7ac8(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10037608;

namespace {
struct MemberPairBinder {
    char unknown_0[0x3C];
    char member_3c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0217d1ec(void* object) {
    Pair pair;

    fn_032c7ac8(object);
    pair.second = &data_10263910;
    pair.first = &data_10037608;
    fn_030ea11c(object, static_cast<MemberPairBinder*>(object)->member_3c, &pair.first);
}

extern "C" bool fn_0217d958(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217d964(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217d970(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217d97c(void*) { return false; }

extern "C" bool fn_0217d984(void*) { return false; }

extern "C" bool fn_0217d98c(void* p) { return true; }

extern "C" bool fn_0217d994(void* p) { return false; }

extern "C" bool fn_0217d99c(void* p) { return false; }

extern "C" bool fn_0217d9a4(void*) { return true; }

extern "C" void fn_0217d9ac(void*) {}

extern "C" void* fn_0217d9b0(void*, void*) { return 0; }

extern "C" int fn_0217d9b8(const void*) { return 0; }

extern "C" bool fn_0217d9c0(void*, void*, void*) { return true; }

extern "C" void* fn_0217d9c8(const void*) { return 0; }

extern "C" bool fn_0217d9d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217d9e4(void*) {}

extern "C" void* fn_0217d9e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217d9f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488118, data_1048811c, data_100373d8, Pointer,
                            data_10488110, data_10488114, data_100373c8, Pointer, data_10485ed4,
                            data_10486d3c, data_100373b8, Pointer, data_10485ed0, data_10486d38,
                            data_100373a8);

extern "C" bool fn_0217d9f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
