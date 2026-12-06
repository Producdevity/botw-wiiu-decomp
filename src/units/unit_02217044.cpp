#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10056eb0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02217618(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02216e94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02217618(storage, a);
    *(const void**)((char*)storage + 12) = &data_10056eb0;
    void* member = (char*)storage + 88;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_022176f0(void* object, unsigned flags);

extern "C" void fn_02216f28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022176f0, 0, 0>(object, release_flags);
}

extern "C" void fn_022177ac();

extern "C" void fn_02216fb8() { fn_022177ac(); }

extern "C" void fn_02217c54(void* context);

extern "C" void fn_022177b0(void* context);

extern "C" void fn_02216fbc(void* context) {
    __schedule_barrier();
    fn_02217c54(context);
    fn_022177b0(context);
}

typedef int s32;

extern "C" void fn_022177b4(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10056e9c;

namespace {
struct MemberPairBinder {
    char unknown_0[0x58];
    char member_58[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02216ff0(void* object) {
    Pair pair;

    fn_022177b4(object);
    pair.second = &data_10263910;
    pair.first = &data_10056e9c;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_58, &pair.first);
}

extern "C" unsigned data_104ad1b8;

extern "C" float data_104ad1bc;

extern "C" float data_104ad1c0;

extern "C" unsigned data_104ad1c4;

extern "C" const float data_10056ea8;

extern "C" const float data_10056eac;

extern "C" void fn_02217044() {
    data_104ad1b8 = 0;
    data_104ad1bc = data_10056ea8;
    data_104ad1c0 = data_10056eac;
    data_104ad1c4 = 0x8004efu;
}

extern "C" bool fn_02217084(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02217090(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221709c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022170a8(void* p) { return false; }

extern "C" bool fn_022170b0(void* p) { return false; }

extern "C" bool fn_022170b8(void* p) { return true; }

extern "C" bool fn_022170c0(void* p) { return false; }

extern "C" bool fn_022170c8(void* p) { return false; }

extern "C" bool fn_022170d0(void* p) { return true; }

extern "C" void* fn_022170dc(void*, void*) { return 0; }

extern "C" int fn_022170e4(const void*) { return 0; }

extern "C" bool fn_022170ec(void* p) { return true; }

extern "C" void* fn_022170f4(const void*) { return 0; }

extern "C" bool fn_022170fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02217110(void*) {}

extern "C" void* fn_02217114(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221711c(void*, const void*) { return true; }

extern "C" bool fn_02217124(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104889d0, data_104889d4, data_10056e8c, Pointer,
                            data_104889c8, data_104889cc, data_10056e7c, Pointer, data_10488978,
                            data_1048897c, data_10056e6c, Token, data_10485ed4, data_10486d3c,
                            data_10056e5c, Token, data_10485ed0, data_10486d38, data_10056e4c);

extern "C" bool fn_0221712c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
