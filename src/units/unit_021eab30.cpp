#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1004ce10;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_021ead54(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021ea9f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021ead54(storage, a);
    *(const void**)((char*)storage + 12) = &data_1004ce10;
    void* member = (char*)storage + 40;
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

extern "C" void fn_021eadec(void* object, unsigned flags);

extern "C" void fn_021eaa88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021eadec, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_021eb0e8(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1004ce00;

namespace {
struct MemberPairBinder {
    char unknown_0[0x28];
    char member_28[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021eaadc(void* object) {
    Pair pair;

    fn_021eb0e8(object);
    pair.second = &data_10263910;
    pair.first = &data_1004ce00;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_28, &pair.first);
}

extern "C" bool fn_021eab84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021eab90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021eab9c(void* p) { return false; }

extern "C" bool fn_021eaba4(void* p) { return false; }

extern "C" bool fn_021eabac(void* p) { return true; }

extern "C" bool fn_021eabb4(void* p) { return false; }

extern "C" bool fn_021eabbc(void* p) { return false; }

extern "C" bool fn_021eabc4(void* p) { return true; }

extern "C" void* fn_021eabd0(void*, void*) { return 0; }

extern "C" int fn_021eabd8(const void*) { return 0; }

extern "C" bool fn_021eabe0(void* p) { return true; }

extern "C" void* fn_021eabe8(const void*) { return 0; }

extern "C" bool fn_021eabf0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021eac04(void*) {}

extern "C" void* fn_021eac08(const void*, unsigned int) { return 0; }

extern "C" bool fn_021eac10(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488894, data_10488898, data_1004cdf0, Pointer,
                            data_1048888c, data_10488890, data_1004cde0, Pointer, data_10485ed4,
                            data_10486d3c, data_1004cdd0, Pointer, data_10485ed0, data_10486d38,
                            data_1004cdc0);

extern "C" bool fn_021eac18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
