#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_038d3b68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038d3b7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038d3c50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038d3d24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_038d475c(void* p) { return 4; }

extern "C" void fn_038d47b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_038d4830(void* p) { return true; }

extern "C" bool fn_038d483c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104964bc, data_10496808, data_10332b98, Pointer,
                            data_10485f08, data_1048b0d8, data_10332b88, Pointer, data_10485eec,
                            data_104868ec, data_10332b78, Pointer, data_10485ee8, data_10486a8c,
                            data_10332b68);

extern "C" bool fn_038d4864(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_038d4960(void* p) { return true; }

extern "C" void fn_038d4968(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038d4d34(int);

extern "C" void fn_038d4b4c(int value) { fn_038d4d34(value); }

namespace {
struct LockedMemberCallTarget {
    char unknown_0[0x10];
    char member_10[1];
};
} // namespace

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_038d4da0(void*, void*);

extern "C" void fn_038d4b50(void* object, void* context) {
    fn_030bb668(static_cast<LockedMemberCallTarget*>(object)->member_10);
    fn_038d4da0(object, context);
    fn_030bb69c(static_cast<LockedMemberCallTarget*>(object)->member_10);
}

extern "C" void fn_038d4ba0(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_038d4ba4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_030b70fc(void*);

extern "C" s32 data_10332eec;

extern "C" s32** fn_038d4df4(s32** object) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0x14U)), ((result == 0) == 0))) {
        fn_030b70fc(result);
        *result = &data_10332eec;
    }
    return result;
}

extern "C" void fn_030b7184(void* object, unsigned flags);

extern "C" void fn_038d4e48(void* object, unsigned flags) {
    teardown::destroy<fn_030b7184, 0, 0>(object, flags);
}

extern "C" int fn_038d4f14(void* p) { return 4; }

extern "C" void fn_038d5ac0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038d5ea0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038d5eb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_038d5ed4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038d5fa8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_038d610c(void* p) { return true; }

extern "C" bool fn_038d6118(void* p) { return true; }

extern "C" bool fn_038d6140(void* p) { return true; }

extern "C" void* fn_038d979c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" s32 data_10333284;

extern "C" s32** fn_038d97c8(s32** object) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0x14U)), ((result == 0) == 0))) {
        fn_030b70fc(result);
        *result = &data_10333284;
    }
    return result;
}

extern "C" void fn_038d981c(void* object, unsigned flags) {
    teardown::destroy<fn_030b7184, 0, 0>(object, flags);
}

extern "C" int fn_038d9870(void* p) { return 4; }

extern "C" void* fn_034aa034(void*, const void*);

extern "C" unsigned char data_10333450[];

extern "C" void* fn_038da288(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_034aa034(storage, arg);
    *(const void**)((char*)storage + 0) = data_10333450;
    return storage;
}

extern "C" unsigned fn_038daa40(void* p) { return *(unsigned*)((char*)p + 120); }

extern "C" void fn_038dac98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_038dad58(void* p) { return true; }

extern "C" bool fn_038dad88(void* p) { return true; }

extern "C" bool fn_038dad94(void* p) { return true; }

extern "C" void fn_038dadbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_038db4d8(const InferredObject* object) { return object->value + 76u; }

extern "C" void fn_034b21a0(int);

extern "C" void fn_038db660(void* object) { fn_034b21a0(*(int*)((char*)object + 4)); }

extern "C" int fn_038dbaf8(void* p) { return 6; }

extern "C" int fn_038dbc48(void* p) { return 4; }

extern "C" bool fn_038dbd4c(void* p) { return true; }
