#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022362c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022363d4(void* p) { return true; }

extern "C" bool fn_02236680(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223668c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02236698(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022366a4(void* p) { return false; }

extern "C" bool fn_022366ac(void* p) { return false; }

extern "C" bool fn_022366bc(void* p) { return false; }

extern "C" bool fn_022366c4(void* p) { return false; }

extern "C" bool fn_022366cc(void* p) { return true; }

extern "C" void* fn_022366d8(void*, void*) { return 0; }

extern "C" int fn_022366e0(const void*) { return 0; }

extern "C" bool fn_022366e8(void* p) { return true; }

extern "C" void* fn_022366f0(const void*) { return 0; }

extern "C" bool fn_022366f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223670c(void*) {}

extern "C" void* fn_02236710(const void*, unsigned int) { return 0; }

extern "C" bool fn_022368cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f0c, data_10488f10, data_1005de80, Token,
                            data_10485ed4, data_10486d3c, data_1005de70, Token, data_10485ed0,
                            data_10486d38, data_1005de60);

extern "C" bool fn_022368d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02236a54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02236b60(void* p) { return true; }

extern "C" bool fn_02236e0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02236e18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02236e24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02236e30(void* p) { return false; }

extern "C" bool fn_02236e38(void* p) { return false; }

extern "C" bool fn_02236e48(void* p) { return false; }

extern "C" bool fn_02236e50(void* p) { return false; }

extern "C" bool fn_02236e58(void* p) { return true; }

extern "C" void* fn_02236e64(void*, void*) { return 0; }

extern "C" int fn_02236e6c(const void*) { return 0; }

extern "C" bool fn_02236e74(void* p) { return true; }

extern "C" void* fn_02236e7c(const void*) { return 0; }

extern "C" bool fn_02236e84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02236e98(void*) {}

extern "C" void* fn_02236e9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02237058(void*, const void*) { return true; }

extern "C" void fn_02237218(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02237354(void* p) { return true; }

extern "C" bool fn_02237738(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02237744(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02237750(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223775c(void* p) { return false; }

extern "C" bool fn_02237764(void* p) { return false; }

extern "C" bool fn_02237774(void* p) { return false; }

extern "C" bool fn_0223777c(void* p) { return false; }

extern "C" bool fn_02237784(void* p) { return true; }

extern "C" void* fn_02237790(void*, void*) { return 0; }

extern "C" int fn_02237798(const void*) { return 0; }

extern "C" bool fn_022377a0(void* p) { return true; }

extern "C" void* fn_022377a8(const void*) { return 0; }

extern "C" bool fn_022377b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022377c4(void*) {}

extern "C" void* fn_022377c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02237984(void*, const void*) { return true; }

extern "C" void fn_02237b44(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02237c7c(void* p) { return true; }

extern "C" bool fn_02238060(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223806c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02238078(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02238084(void* p) { return false; }

extern "C" bool fn_0223808c(void* p) { return false; }

extern "C" bool fn_0223809c(void* p) { return false; }

extern "C" bool fn_022380a4(void* p) { return false; }

extern "C" bool fn_022380ac(void* p) { return true; }

extern "C" void* fn_022380b8(void*, void*) { return 0; }

extern "C" int fn_022380c0(const void*) { return 0; }

extern "C" bool fn_022380c8(void* p) { return true; }

extern "C" void* fn_022380d0(const void*) { return 0; }

extern "C" bool fn_022380d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022380ec(void*) {}

extern "C" void* fn_022380f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022382ac(void*, const void*) { return true; }

extern "C" void fn_0223846c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022385d8(void* p) { return true; }

extern "C" bool fn_022389bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022389c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022389d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022389e0(void* p) { return false; }

extern "C" bool fn_022389e8(void* p) { return false; }

extern "C" bool fn_022389f8(void* p) { return false; }

extern "C" bool fn_02238a00(void* p) { return false; }

extern "C" bool fn_02238a08(void* p) { return true; }

extern "C" void* fn_02238a14(void*, void*) { return 0; }

extern "C" int fn_02238a1c(const void*) { return 0; }

extern "C" bool fn_02238a24(void* p) { return true; }

extern "C" void* fn_02238a2c(const void*) { return 0; }

extern "C" bool fn_02238a34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02238a48(void*) {}

extern "C" void* fn_02238a4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02238c08(void*, const void*) { return true; }

extern "C" void fn_0223a5c0(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 516);
    out[1] = *(const float*)(q + 532);
    out[2] = *(const float*)(q + 548);
}

extern "C" float fn_0223a5e0(void* p) { return *(float*)(*(char**)((char*)p + 104) + 0); }

extern "C" void fn_0223a984(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0223a998(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0223a9ac(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0223aa80(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" bool fn_0223ab68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223ab74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223ab80(void* p) { return false; }

extern "C" bool fn_0223ab88(void* p) { return false; }

extern "C" bool fn_0223ab90(void* p) { return true; }

extern "C" bool fn_0223ab98(void* p) { return false; }

extern "C" bool fn_0223aba0(void* p) { return false; }

extern "C" bool fn_0223aba8(void* p) { return true; }

extern "C" void* fn_0223abb4(void*, void*) { return 0; }

extern "C" int fn_0223abbc(const void*) { return 0; }

extern "C" bool fn_0223abc4(void* p) { return true; }

extern "C" void* fn_0223abcc(const void*) { return 0; }

extern "C" bool fn_0223abd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223abe8(void*) {}

extern "C" void* fn_0223abec(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223abf4(void*, const void*) { return true; }

typedef int s32;

typedef unsigned char u8;

namespace {
struct Node {
    unsigned char unknown_0[0xB];
    unsigned char flags;
};
} // namespace

extern "C" int fn_03794838(void*, void*, void*);

extern "C" u8 fn_0223abfc(void* object) {
    s32 result = 1;
    if (fn_03794838(object, 0, 0) == 0 && !(((Node*)object)->flags & 1)) {
        result = 0;
    }
    return result;
}
