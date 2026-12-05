#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0307f714(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0307f728(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0307f7fc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0307fa54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0307fa68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0307fbec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0307fc00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0307fc14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0307fc28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0307fc3c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0307fd10(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0307fde4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0307fdf8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0307fecc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0307ffa0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03080074(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03080148(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03080184(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_030801c4() {}

extern "C" void fn_030801c8() {}

extern "C" void fn_030801cc() {}

extern "C" int fn_030801d0() { return 0; }

extern "C" int fn_02dbeeb0(void*);

extern "C" void* data_10464064;

extern "C" unsigned char fn_0308060c(void*) {
    int result = 0;
    if (data_10464064 != 0 && fn_02dbeeb0(data_10464064) != 0) {
        result = 1;
    }
    return result;
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_03a31898(void*, void*, void*, int);

extern "C" void fn_03a3bc0c(void*, void*);

namespace {
struct Node {
    char padding_0[0x44];
    void* handle;
    char padding_48[0xD];
    u8 state;
};
} // namespace

extern "C" void fn_03082394(void* object, void* other, s32 skip) {
    u8 state;
    void* handle;
    void* otherHandle;
    void* flag;

    if (object != 0) {
        state = ((Node*)object)->state;
        if (((s32)state == 0) || ((s32)state == 3)) {
            flag = (void*)1;
            if (skip != 0) {
                flag = 0;
            }
            fn_03a31898(object, 0, flag, 1);
        }
        handle = ((Node*)object)->handle;
        if ((handle != 0) && (other != 0) && ((s32)((Node*)other)->state != 0)) {
            otherHandle = ((Node*)other)->handle;
            if (otherHandle != 0) {
                fn_03a3bc0c(handle, otherHandle);
            }
        }
    }
}

typedef float f32;

extern "C" f32 data_1025dd18;

extern "C" s32 fn_03082c24(s32 ascending, f32 value, f32 limit, f32 point) {
    if (ascending != 0) {
        if (!(value < limit)) {
            return 0;
        }
    } else if (!(limit < value)) {
        return 0;
    }
    if ((point == limit) || (((value - point) * (limit - point)) < data_1025dd18)) {
        return 1;
    }
    return 0;
}

typedef s32 (*VirtualFn)(void*);

namespace {
struct VTable {
    VirtualFn slots[8];
};

struct Object {
    void* key;
    VTable* vtable;
};
} // namespace

extern "C" int fn_024b60f8(void);

extern "C" int fn_0310d4b4(void*, void*);

extern "C" void* data_1046ca84;

extern "C" s32 fn_0308812c(void* object) {
    void* manager = data_1046ca84;
    if (manager == 0) {
        return 0;
    }
    ((Object*)object)->vtable->slots[7](object);
    s32 result = fn_0310d4b4(manager, ((Object*)object)->key);
    return result * fn_024b60f8();
}

extern "C" int fn_02de0780(void);

extern "C" int fn_02de09a4(void);

extern "C" int fn_02de09e0(void);

extern "C" int fn_02de09ec(void);

extern "C" u8 fn_030899d0(void) {
    s32 result;

    result = 1;
    if ((fn_02de09a4() == 0) && (fn_02de0780() == 0) && (fn_02de09e0() == 0) &&
        (fn_02de09ec() == 0)) {
        result = 0;
    }
    return result;
}

extern "C" char* data_1047c258;

extern "C" int fn_03089f98() {
    if (!data_1047c258)
        return 30;
    return *(int*)(data_1047c258 + 232);
}

extern "C" void* data_1046bdd8;

extern "C" unsigned char fn_03089fb4() {
    return static_cast<unsigned char*>(data_1046bdd8)[0x40764];
}

extern "C" unsigned char fn_03089fc8() { return *(unsigned char*)((char*)data_1046bdd8 + 264037); }
