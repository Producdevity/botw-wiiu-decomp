#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_02ec8634(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02ec8648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ec865c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02ec8730(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* data_10469a7c;

extern "C" void* data_10469a78;

extern "C" void fn_02ec8a54() {
    if (data_10469a7c) {
        void* p = data_10469a7c;
        data_10469a7c = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_10469a78) {
            void* q = data_10469a78;
            (*(void (**)(void*, int))(*(char**)((char*)q + 560) + 12))(q, 3);
        }
        data_10469a78 = 0;
    }
}

extern "C" unsigned fn_02ec8e28(void*, unsigned value, unsigned mask, unsigned replacement) {
    return (value & mask) ? replacement : 0;
}

extern "C" char* fn_02ec9a50(char* self) {
    if (*(int*)(self + 72) != 7)
        return 0;
    return self + 16;
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_03c91c08(void*);

namespace {
struct TypeQueryGate {
    char unknown_0[0x48];
    s32 type;
};
} // namespace

extern "C" u8 fn_02ec9aa4(void* object) {
    TypeQueryGate* self = static_cast<TypeQueryGate*>(object);
    s32 result = 0;

    if (self->type == 7 && fn_03c91c08(self) == 2) {
        result = 1;
    }
    return result;
}
