#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_039a5844() {}

extern "C" void fn_039a5f70(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

namespace {
struct InferredObject {
    unsigned char unknown_0[18136];
    unsigned int value;
};
} // namespace

extern "C" bool fn_039a5f78(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return object->value != 0;
}

struct Opaque_039a5f88 {
    unsigned char unknown_0[16868];
    unsigned int value;
};

extern "C" bool fn_039a5f88(const Opaque_039a5f88* object) { return object->value != 0; }

extern "C" void fn_039995e0(int, int, int, int);

extern "C" void fn_039a87b8(int value, int index, int count) {
    fn_039995e0(value, 1, index, count);
}

extern "C" void fn_03a240a4(int, int, int, int);

extern "C" void fn_039a8c78(int value) { fn_03a240a4(value + 16576, 1, 1, 0); }

typedef int s32;

extern "C" void fn_039ddb98(void*, void*);

extern "C" void fn_03a24bbc(void*, void*);

extern "C" void fn_039a98dc(s32 address, void* context) {
    fn_03a24bbc((void*)(address + 0x40C0), context);
    fn_039ddb98((void*)(address + 0x1240), context);
}

extern "C" int fn_039a9638(void*, void*, int, int, int);

extern "C" void fn_039a9944(void* object, void* context) {
    fn_039a9638(object, context, 4, 3, 0);
    fn_039a9638(object, context, 1, 4, 3);
}

extern "C" void fn_039ad348(void* object, unsigned flags) {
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

extern "C" void* fn_039ad438(void* memory, void* payload) {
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

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_039ad6c4(const unsigned* value) { return *value; }

extern "C" bool fn_039ad79c(void* p) { return true; }

extern "C" int fn_039ad7a4(void* p) { return -1; }

extern "C" bool fn_039ad810(void* p) { return false; }

extern "C" bool fn_039ad81c(void* p) { return true; }

extern "C" unsigned fn_039ad978(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_039ada70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_039adac4(void* p) { *((unsigned char*)p + 1212) = 0; }

extern "C" unsigned* fn_039b3254(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 1;
    }
    return context;
}

extern "C" void fn_039b3374(void* p, unsigned v) { *(unsigned*)((char*)p + 4) = v; }

extern "C" unsigned fn_039b4a54(void* p) { return *(unsigned*)((char*)p + 2560); }

extern "C" unsigned fn_039b4a5c(void* p) { return *(unsigned*)((char*)p + 2564); }

extern "C" void fn_039ba9a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039ba9bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039ba9d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039ba9e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039ba9f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039baa0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039baa20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039baa34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039baab0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_039bac54(void* memory, void* payload) {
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

extern "C" void* fn_039baca4(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" void fn_039bacc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_039bacd4(unsigned char* object) { return object + 12; }

extern "C" unsigned char* fn_039bacdc(unsigned char* base, unsigned index) {
    if (index < 42) {
        return base + index * 16;
    }
    return base;
}

extern "C" void fn_039bacf0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039bad04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039bae88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039bae9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_039baeb0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039baf84(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039bb058(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039bb06c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039bb080(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039bb154(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039bb228(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_039bb24c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_039bb3d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039bb56c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039bbdf8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039bc044(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039bc118(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039bc3b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039bc600(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039bc6d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039bc6e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039bc7bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_039bc8a4(void* p) { return true; }

extern "C" bool fn_039bc8b0(void* p) { return true; }
