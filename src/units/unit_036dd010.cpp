#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_036d2d60(void* p) { *(int*)((char*)p + 100) = 0; }

extern "C" void fn_0308e808(struct ListLink*);

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_036d2f2c(void*, void*);

extern "C" void fn_036de330(void*, void*);

namespace {
struct Owner {
    char padding_0[0x50];
    char lock;
    char padding_51[0x1147];
    char list;
    char padding_1199[0x21A0 - 0x1199];
    int count;
    int linkOffset;
};
struct Node {
    char padding_0[0x2C];
    unsigned flags;
};
} // namespace

extern "C" void fn_036d2f94(void* object, void* node) {
    Owner* owner = (Owner*)object;
    void* lock = &owner->lock;
    fn_030bb668(lock);
    fn_0308e808((ListLink*)((char*)node + owner->linkOffset));
    owner->count -= 1;
    fn_036de330(&owner->list, node);
    ((Node*)node)->flags &= 0xBFFFFFFF;
    fn_036d2f2c(object, node);
    fn_030bb69c(lock);
}

extern "C" void fn_036d3020(void*, void*);

extern "C" void fn_036d877c(void*, void*, void*);

extern "C" void fn_036d9068(void* object, void* context) {
    fn_036d877c(object, context, 0);
    fn_036d3020(object, context);
}

extern "C" void fn_036dd074(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_036dd088() {}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb69c(void*);

extern "C" unsigned char data_10306390[];

extern "C" void fn_036dd0f0(void* self, int flags) {
    unsigned char* vtable = data_10306390;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_030bb69c(*(void**)self);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_036dd14c(void* memory, void* payload) {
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

typedef void (*Fn)(void*);

extern "C" unsigned fn_036dd19c(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" unsigned fn_036dd1d8(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" void fn_036dd904(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_036dd918(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036dd9ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036ddc44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_036ddc58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_036ddc6c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036ddd40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036dde14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_036ddefc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036ddfd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_036de410(int value, int index) {
    return (((unsigned)value) < index) ? ((value - index) - 15) : (value - index);
}
