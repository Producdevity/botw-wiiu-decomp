#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0220d048(void*, const void*);

extern "C" unsigned char data_10059660[];

extern "C" void* fn_0221f960(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0220d048(storage, a);
    *(const void**)((char*)storage + 12) = data_10059660;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_0220d0bc(void* object, unsigned flags);

extern "C" void fn_0221f9cc(void* object, unsigned flags) {
    teardown::destroy<fn_0220d0bc, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0220d320(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1005964c;

namespace {
struct MemberPairBinder {
    char unknown_0[0x1C];
    char member_1c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0221fa30(void* object) {
    Pair pair;

    fn_0220d320(object);
    pair.second = &data_10263910;
    pair.first = &data_1005964c;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_1c, &pair.first);
}

extern "C" bool fn_0221fc40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221fc4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221fc58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221fc64(void*) { return false; }

extern "C" bool fn_0221fc6c(void*) { return false; }

extern "C" bool fn_0221fc74(void* p) { return true; }

extern "C" bool fn_0221fc7c(void* p) { return false; }

extern "C" bool fn_0221fc84(void* p) { return false; }

extern "C" bool fn_0221fc8c(void*) { return true; }

extern "C" void fn_0221fc94(void*) {}

extern "C" void* fn_0221fc98(void*, void*) { return 0; }

extern "C" int fn_0221fca0(const void*) { return 0; }

extern "C" bool fn_0221fca8(void*, void*, void*) { return true; }

extern "C" void* fn_0221fcb0(const void*) { return 0; }

extern "C" bool fn_0221fcb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221fccc(void*) {}

extern "C" void* fn_0221fcd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221fcd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488dc4, data_10488dc8, data_1005962c, Pointer,
                            data_10488b68, data_10488b6c, data_1005961c, Pointer, data_10485ed4,
                            data_10486d3c, data_1005960c, Pointer, data_10485ed0, data_10486d38,
                            data_100595fc);

extern "C" bool fn_0221fce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
