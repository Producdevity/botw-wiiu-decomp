#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

namespace {
struct InferredInner {
    unsigned char unknown_0[244];
    unsigned int value;
};

struct InferredObject {
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_02055abc(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned int fn_02056158(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_020578b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_020578c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020578d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_020579ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned data_10486c30;

extern "C" RuntimeTag data_10486c2c;

extern "C" const RuntimeVTable data_10009b98;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10009b98; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486c2c;
    if (data_10486c30 == 0) {
        data_10486c30 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02057a94(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
