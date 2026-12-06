#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" unsigned fn_03625f78(void* p) { return *(unsigned*)((char*)p + 0); }

extern "C" bool fn_03625f8c(void* p) { return false; }

extern "C" bool fn_03625f94(void* p) { return false; }

extern "C" void fn_03625fe0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03625d30(void* object, unsigned flags);

extern "C" void fn_03626148(void* object, unsigned flags) {
    teardown::destroy<fn_03625d30, 0, 0>(object, flags);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[20];
    signed char* value;
};
} // namespace

extern "C" bool fn_03626200(const void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    signed char* value = object->value;
    if (!value)
        return false;
    return *value == 1;
}

extern "C" bool fn_03626228(void* object) { return (*(int*)((char*)object + 24)) > 0; }

namespace {
struct BufferStoreTarget {
    unsigned char unknown_0[0x14];
    signed char* buffer;
};
} // namespace

extern "C" void fn_03626278(void* object, signed char* buffer) {
    if (buffer != 0) {
        static_cast<BufferStoreTarget*>(object)->buffer = buffer;
        *buffer = 0;
    }
}

extern "C" void fn_03626290(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 20)) = 0;
    *(int*)((char*)object + 20) = 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03626404(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036264d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_036264ec(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

extern "C" bool fn_036264f8(void* p) { return true; }

extern "C" void fn_03626148(void* object, unsigned flags);

extern "C" void fn_03626568(void* object, unsigned flags) {
    teardown::destroy<fn_03626148, 0, 0>(object, flags);
}

extern "C" void fn_036265e4(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_03626794(void* object, unsigned flags) {
    teardown::destroy<fn_03626148, 0, 0>(object, flags);
}
