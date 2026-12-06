#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_021db0e8(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10024e34;

namespace {
struct MemberPairBinder {
    char unknown_0[0x8C];
    char member_8c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02113df0(void* object) {
    Pair pair;

    fn_021db0e8(object);
    pair.second = &data_10263910;
    pair.first = &data_10024e34;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_8c, &pair.first);
}

extern "C" void fn_02113e44(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 144);
    out[1] = *(const float*)(q + 148);
    out[2] = *(const float*)(q + 152);
}

extern "C" bool fn_02114088(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02114094(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021140a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021140ac(void* p) { return false; }

extern "C" bool fn_021140b4(void* p) { return false; }

extern "C" bool fn_021140bc(void* p) { return true; }

extern "C" bool fn_021140c4(void* p) { return false; }

extern "C" bool fn_021140cc(void* p) { return false; }

extern "C" bool fn_021140d4(void* p) { return true; }

extern "C" void* fn_021140e0(void*, void*) { return 0; }

extern "C" int fn_021140e8(const void*) { return 0; }

extern "C" bool fn_021140f0(void* p) { return true; }

extern "C" void* fn_021140f8(const void*) { return 0; }

extern "C" bool fn_02114100(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02114114(void*) {}

extern "C" void* fn_02114118(const void*, unsigned int) { return 0; }

extern "C" bool fn_02114120(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104879b4, data_104879b0, data_10024e18, Pointer,
                            data_104879ac, data_104879a8, data_10024e08, Pointer, data_10485ed4,
                            data_10486d3c, data_10024df8, Pointer, data_10485ed0, data_10486d38,
                            data_10024de8);

extern "C" bool fn_02114128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
