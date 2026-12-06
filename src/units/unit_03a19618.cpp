#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03a10b00(void* p) { *(int*)((char*)p + 752) = 0; }

extern "C" void fn_03a122f0(void* p, unsigned v) { *(unsigned*)((char*)p + 800) = v; }

extern "C" void fn_03a122f8(void* p, float v) { *(float*)((char*)p + 852) = v; }

namespace {
struct InferredObject {
    unsigned char unknown_0[780];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_03a1269c(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 23) & 0x1u);
}

extern "C" void fn_03a12fc8(void* object) {
    *(unsigned char*)((char*)object + 836) = (*(int*)((char*)object + 804)) == 0;
}

extern "C" unsigned char data_10357d24[];

extern "C" unsigned char data_10357d44[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0309f8cc(void*);

extern "C" void fn_030a5ab4(void* object, unsigned flags);

namespace {
struct DualVtableDestroyTarget {
    unsigned char unknown_0[0x1C];
    unsigned char member[0xC];
    const void* second_vtable;
    unsigned char unknown_2c[0x24];
    const void* vtable;
};
} // namespace

extern "C" void fn_03a14cac(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        static_cast<DualVtableDestroyTarget*>(object)->vtable = data_10357d24;
        static_cast<DualVtableDestroyTarget*>(object)->second_vtable = data_10357d44;
        fn_0309f8cc(object);
        fn_030a5ab4(static_cast<DualVtableDestroyTarget*>(object)->member, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03a14f8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a14fa0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a14fb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a14fc8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a1509c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a15170(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a15200(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a152d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03a15d5c(void* p) { return true; }

extern "C" int fn_03a15d64(void* p) { return -1; }

extern "C" bool fn_03a15dd0(void* p) { return false; }

extern "C" bool fn_03a15ddc(void* p) { return true; }

extern "C" void* data_1047e410;

extern "C" void* data_1047e40c;

extern "C" void fn_03a15fe4() {
    if (data_1047e410) {
        void* p = data_1047e410;
        data_1047e410 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047e40c) {
            void* q = data_1047e40c;
            (*(void (**)(void*, int))(*(char**)q + 20))(q, 3);
        }
        data_1047e40c = 0;
    }
}

extern "C" void fn_03a1610c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03a16b28(void* object) {
    return ((*(int*)((char*)object + 20)) + 196608) + 15068;
}

extern "C" int fn_03a16b28(void* object);

extern "C" bool fn_03a1b0c4(int context);

extern "C" bool fn_03a16b38(void* context) { return fn_03a1b0c4(fn_03a16b28(context)); }

extern "C" int fn_03a16ba8(void* object) {
    return ((*(int*)((char*)object + 20)) + 196608) + 15088;
}

extern "C" void fn_03a16ec4(void* p, unsigned v) { *(unsigned*)((char*)p + 24) = v; }

extern "C" void fn_03a1753c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a17914(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a17928(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a179fc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a17ad0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
