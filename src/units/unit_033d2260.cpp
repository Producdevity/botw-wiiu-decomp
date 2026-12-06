#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" void fn_034ebca0(void*, void*);

extern "C" void fn_03984eec(void*);

namespace {
struct ListChildStateTarget {
    void* child;
    char list[0x1C];
    s32 state;
};
} // namespace

extern "C" void fn_033c8608(void* self, s32 item) {
    ListChildStateTarget* object = static_cast<ListChildStateTarget*>(self);
    void* child;

    fn_034ebca0(object->list, (void*)item);
    child = object->child;
    if (child != 0) {
        fn_03984eec(child);
    }
    object->state = 1;
}

extern "C" int fn_033c8774(void* self) {
    int result;
    if ((unsigned int)*(signed char*)((char*)self + 1) >= 10 ||
        (unsigned int)*(signed char*)((char*)self + 2) >= 8 ||
        (!(*(unsigned char*)self & 1) && (unsigned int)*(signed char*)((char*)self + 3) >= 16)) {
        result = 0;
        return result;
    }
    return 1;
}

extern "C" unsigned char data_102bccf4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_033c8ef4(void*);

extern "C" void fn_033c90b4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 80)) = data_102bccf4;
        fn_033c8ef4(object);
        fn_030bb614(object, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_033c9370(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 1) = value;
    *(int*)((char*)object + 4) = index;
    *(unsigned char*)object = 1;
}

typedef unsigned char u8;

extern "C" void fn_033ca654(void*, void*);

extern "C" void fn_033cf034(void*, int, void*);

extern "C" void fn_033cfe7c(u8* flags, void* context) {
    struct {
        s32 f8;
    } sp;

    fn_033cf034(&sp.f8, *flags & 1, context);
    fn_033ca654(flags, &sp.f8);
}

extern "C" int fn_033d0340() { return 1680; }

extern "C" void* data_1047c318;

extern "C" void fn_033d0524(void*, int);

extern "C" void fn_03984eb0(int, int, int, int);

namespace {
struct Settings {
    char unknown_0[228];
    int mode;
};
struct Entry {
    char unknown_0[32];
    int id;
};
} // namespace

extern "C" void fn_033d0594(int* handle, void* entry, int flags) {
    int mode;

    mode = ((Settings*)data_1047c318)->mode;
    fn_033d0524(entry, flags);
    fn_03984eb0(*handle, ((Entry*)entry)->id, 0, mode);
}

extern "C" int fn_033d1218(unsigned value) {
    switch (value) {
    case 21:
    case 22:
        return 1;
    }
    return 0;
}

extern "C" void fn_033d2a0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_033d2a20(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" void fn_033d2b14(int value, void* object) {
    *(int*)((char*)object + 4) = (*(int*)((char*)object + 4)) + 1;
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_033d2b24(void* memory, void* payload) {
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

extern "C" bool fn_033d2ea4(void* object, int value) {
    unsigned short* field = (unsigned short*)object;
    unsigned short bits = (*field & value) != 0;
    return bits;
}

extern "C" bool fn_033d2eb8(void* object, int value) {
    int* field = (int*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" void* fn_033d2ee8(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

extern "C" void fn_033d3040(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033d3054(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033d3218(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033d32ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_033d3300(InferredObject* object) { object->value += 136u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_033d3310(const unsigned* value) { return *value; }

extern "C" void fn_033d3318(InferredObject* object) { object->value += 64u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_033d3328(const unsigned* value) { return *value; }

extern "C" void fn_033d34b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033d34c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033d34dc(InferredObject* object) { object->value += 88u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_033d34ec(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_033d34f4(const unsigned* value) { return *value; }

extern "C" BufferedSafeString* fn_033d351c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033d35f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033d36c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1046ed82[];

extern "C" void* fn_033d36d8() { return data_1046ed82; }

extern "C" unsigned char data_1046ed80[];

extern "C" void* fn_033d36e4() { return data_1046ed80; }

extern "C" unsigned char data_1046ed81[];

extern "C" void* fn_033d36f0() { return data_1046ed81; }

extern "C" unsigned char data_1046ed8c[];

extern "C" void* fn_033d36fc() { return data_1046ed8c; }

extern "C" unsigned char data_1046ed8d[];

extern "C" void* fn_033d3708() { return data_1046ed8d; }

extern "C" void* fn_033d3774(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 28;
    return base;
}

extern "C" void* fn_033d3990(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 56;
    return base;
}
