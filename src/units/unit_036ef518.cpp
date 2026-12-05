#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_036de4d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a64798(int, int);

extern "C" void fn_036e6d90(void* object) {
    fn_03a64798(*(int*)object, *(int*)((char*)object + 4));
}

extern "C" void fn_036ea1f8(void* p, unsigned v) { *(unsigned*)((char*)p + 1552) = v; }

extern "C" void fn_036ef53c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_036ef550(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_036ef5a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_036ef5b4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_036ef688(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_036ef8e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_036efdb4(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1172);
}

extern "C" int fn_036efdc4(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1504);
}

extern "C" int fn_036efdd4(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1532);
}

extern "C" int fn_036efde8(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1156);
}

extern "C" int fn_036efdf8(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1492);
}

extern "C" int fn_036efe08(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1520);
}

extern "C" int fn_036efe30(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1152);
}

extern "C" int fn_036efe40(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1468);
}

extern "C" int fn_036efe50(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1488);
}

extern "C" int fn_036efe78(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1144);
}

extern "C" int fn_036efe88(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1476);
}

extern "C" int fn_036efe98(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1624);
}

extern "C" int fn_036efec0(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 3056);
}

extern "C" int fn_036efed0(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 3776);
}

extern "C" int fn_036efee0(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 4116);
}

extern "C" int fn_036eff08(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1076);
}

extern "C" int fn_036eff18(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1036);
}

extern "C" int fn_036eff28(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 1328);
}

extern "C" int fn_036eff50(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 2236);
}

extern "C" int fn_036eff60(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 2532);
}

extern "C" int fn_036eff70(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 2792);
}

extern "C" unsigned fn_036eff84(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" unsigned fn_036eff8c(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10495d60, data_10495d5c, data_10306be0, Pointer,
                            data_10490498, data_10495d48, data_10306bd0, Pointer, data_10490494,
                            data_10495d40, data_10306bc0, Pointer, data_10490490, data_104957dc,
                            data_10306b70);

extern "C" bool fn_036eff94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_039280f0(void* object, unsigned flags);

extern "C" void fn_036f0090(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_039280f0, 0, 0>(object, release_flags);
}

extern "C" void fn_039270ec(void* object, unsigned flags);

extern "C" void fn_036f0224(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_039270ec, 0, 0>(object, release_flags);
}
