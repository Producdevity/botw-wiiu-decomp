#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

namespace {
struct MemberResetTarget {
    char unknown_0[8];
    char member[1];
    char unknown_9[0x64B];
    int value_654;
};
} // namespace

struct InferredObject;

extern "C" bool fn_03c124c0(const void*);

extern "C" void fn_03c15abc(void*);

extern "C" void fn_030c7888(void* object) {
    if (fn_03c124c0(reinterpret_cast<const InferredObject*>(
            static_cast<MemberResetTarget*>(object)->member)) != 0) {
        fn_03c15abc(static_cast<MemberResetTarget*>(object)->member);
    }
    static_cast<MemberResetTarget*>(object)->value_654 = 0;
}

extern "C" void fn_030c7bc8(void* p, unsigned char v) { *((unsigned char*)p + 1604) = v; }

extern "C" void fn_030c7bd0(void* p, unsigned v) { *(unsigned*)((char*)p + 1608) = v; }

extern "C" void fn_030c7bd8(void* p, unsigned char v) { *((unsigned char*)p + 1612) = v; }

extern "C" void fn_030c8350(void* p, unsigned v) { *(unsigned*)((char*)p + 556) = v; }

extern "C" unsigned data_1048f64c;

extern "C" RuntimeTag data_10492500;

extern "C" const RuntimeVTable data_1027bba4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027bba4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10492500;
    if (data_1048f64c == 0) {
        data_1048f64c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030c8768(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_030c87a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_030c8990(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030c8a64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030c8cf0(void* object, int value, int index) {
    *(int*)((char*)object + 76) = value;
    *(int*)((char*)object + 80) = index;
}
