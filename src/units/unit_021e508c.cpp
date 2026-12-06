#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e4194(void*, const void*);

extern "C" unsigned char data_1004b610[];

extern "C" void* fn_021e4e28(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021e4194(storage, a);
    *(const void**)((char*)storage + 12) = data_1004b610;
    *(unsigned*)((char*)storage + 92) = 0;
    return storage;
}

extern "C" void fn_021e4268(void* object, unsigned flags);

extern "C" void fn_021e4e94(void* object, unsigned flags) {
    teardown::destroy<fn_021e4268, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_021e4924(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004b5f8;

namespace {
struct MemberPairBinder {
    char unknown_0[0x5C];
    char member_5c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021e5038(void* object) {
    Pair pair;

    fn_021e4924(object);
    pair.second = &data_10263910;
    pair.first = &data_1004b5f8;
    fn_030e9c7c(object, static_cast<MemberPairBinder*>(object)->member_5c, &pair.first);
}

extern "C" bool fn_021e50e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e50ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e50f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e5104(void*) { return false; }

extern "C" bool fn_021e510c(void*) { return false; }

extern "C" bool fn_021e5114(void* p) { return true; }

extern "C" bool fn_021e511c(void* p) { return false; }

extern "C" bool fn_021e5124(void* p) { return false; }

extern "C" bool fn_021e512c(void*) { return true; }

extern "C" void fn_021e5134(void*) {}

extern "C" void* fn_021e5138(void*, void*) { return 0; }

extern "C" int fn_021e5140(const void*) { return 0; }

extern "C" bool fn_021e5148(void*, void*, void*) { return true; }

extern "C" void* fn_021e5150(const void*) { return 0; }

extern "C" bool fn_021e5158(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e516c(void*) {}

extern "C" void* fn_021e5170(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e5178(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104887fc, data_10488800, data_1004b5e8, Pointer,
                            data_104887e8, data_104887e4, data_1004b5d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1004b5c8, Pointer, data_10485ed0, data_10486d38,
                            data_1004b5b8);

extern "C" bool fn_021e5180(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
