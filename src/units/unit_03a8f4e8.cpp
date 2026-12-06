#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03a87004(void* p) { *(int*)((char*)p + 6288) = 0; }

extern "C" int fn_03a8a560(int value, void* object) { return *(int*)((char*)object + 4); }

extern "C" int fn_03a8a568(int value, void* object) { return *(int*)((char*)object + 204); }

extern "C" int fn_03a8a6f8(int value, int index) { return index + 400; }

extern "C" float fn_03a8a700(int value, void* object) { return *(float*)((char*)object + 424); }

extern "C" float fn_03a8a708(int value, void* object) { return *(float*)((char*)object + 440); }

namespace {
struct MemberValuesTarget {
    char unknown_0[4];
    char member_4[0xB8];
    char member_bc[0x90];
    char member_14c[0xC];
    float value_158;
    float value_15c;
    void* value_160;
    void* value_164;
};
} // namespace

extern "C" void fn_03a8c7d0(void*, void*, float, float);

extern "C" void fn_03a8c8dc(void*, void*, void*);

extern "C" void fn_03a8cc68(void* object, void* argument) {
    MemberValuesTarget* view = static_cast<MemberValuesTarget*>(object);
    fn_03a8c7d0(view->member_4, argument, view->value_158, view->value_15c);
    fn_03a8c8dc(view->member_bc, view->value_160, view->member_14c);
    view->value_164 = view->value_160;
}

extern "C" int fn_03a8ccb8(void* object) {
    return (*(int*)(*(char**)((char*)object + 312) + 4)) + 920;
}

extern "C" void fn_02f4c3c0(int, int, int, int);

extern "C" void fn_03a8d12c(int value, int index, int count) { fn_02f4c3c0(index, count, 0, 0); }

extern "C" void fn_03a8fa3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fa64(void* object, unsigned flags) {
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

extern "C" void* fn_03a8fa78(void* memory, void* payload) {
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

extern "C" void fn_03a8fc38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fc4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fc60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fc88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fc9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fcb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a8fcc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef void (*Fn)(void*);

extern "C" unsigned fn_03a8fce0(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" void fn_03a9005c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a90070(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a901b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a90284(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a90358(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a9042c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
