#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bd309c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bd3170(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bd3418(unsigned int* output) {
    output[0] = 0u;
    output[1] = 0u;
    output[10] = 0u;
}

extern "C" bool fn_03bd35d4(void* p) { return false; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03bd3774(void*, void*);

extern "C" void fn_03bd37e4(void* arg0, unsigned arg1) {
    const unsigned flags = arg1;
    __schedule_barrier();
    if (arg0 != 0) {
        fn_03bd3774(arg0, (void*)(arg1));
        if ((s32)flags & 1) {
            fn_0308e6d0(arg0);
        }
    }
}

extern "C" int fn_03ba9c30(void*);

extern "C" void fn_03bd3be4(int value) { fn_03ba9c30((void*)(value + 4)); }

extern "C" void fn_03bd3cb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bd3cc4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bd3d98(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bd3e6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Owner {
    unsigned char unknown_0[0x2C];
    void* buffer;
};
} // namespace

extern "C" void fn_03bd2084(void*, void*);

extern "C" void* data_1047f0bc;

extern "C" void fn_03bd3e80(void* owner) {
    void* buffer = static_cast<Owner*>(owner)->buffer;
    if (buffer != 0) {
        fn_03bd2084(data_1047f0bc, buffer);
        static_cast<Owner*>(owner)->buffer = 0;
    }
}

extern "C" unsigned char data_103cec3c[];

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_03bd3ec8(void*);

extern "C" void fn_03bd3f64(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 140)) = data_103cec3c;
        fn_03bd3ec8(object);
        fn_030bb614((char*)object + 76, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedValuesResetTarget {
    char unknown_0[0xC];
    int value_c;
    int value_10;
    char unknown_14[0x38];
    char lock_4c[1];
};
} // namespace

extern "C" void fn_03bd3fcc(void* object) {
    LockedValuesResetTarget* view = static_cast<LockedValuesResetTarget*>(object);
    void* lock = view->lock_4c;
    fn_030bb668(lock);
    view->value_c = 0;
    view->value_10 = 0;
    fn_030bb69c(lock);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[36];
    unsigned short value;
};
} // namespace

extern "C" unsigned int fn_03bd4148(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" unsigned int fn_03bd4154(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

typedef signed char s8;

namespace {
struct Buffer {
    char unknown_0[8];
    s32 size;
    char unknown_c[4];
    char lock[1];
};
} // namespace

extern "C" void fn_03bd6cfc(void* object, s8* flag) {
    Buffer* buffer = (Buffer*)object;
    if (buffer->size != 0 && flag != 0) {
        void* lock = buffer->lock;
        fn_030bb668(lock);
        *flag = 0;
        fn_030bb69c(lock);
    }
}

extern "C" void fn_03bd6eb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bd6ecc(void* p, unsigned char v) { *((unsigned char*)p + 60) = v; }

extern "C" void fn_03bd6ed4(void* p, unsigned char v) { *((unsigned char*)p + 61) = v; }

extern "C" void fn_03bd6fc8(void* p, float v) { *(float*)((char*)p + 76) = v; }

extern "C" void fn_03bd7010(void* p, unsigned v) { *(unsigned*)((char*)p + 84) = v; }

extern "C" void fn_03bd70a8(void* p, unsigned v) { *(unsigned*)((char*)p + 92) = v; }

extern "C" void fn_03bd70f4(void* p, float* q) {
    if (q) {
        q[0] = *(float*)((char*)p + 12);
        q[1] = *(float*)((char*)p + 28);
        q[2] = *(float*)((char*)p + 44);
    }
}

extern "C" unsigned char data_103cee30[];

extern "C" unsigned char data_103cee88[];

extern "C" void fn_03bd71bc(void*);

extern "C" void fn_03bd732c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)object) = data_103cee30;
        {
            const void* const table = data_103cee88;
            (*(const void**)((char*)object + 12)) = table;
        }
        fn_03bd71bc(object);
        fn_030bb614((char*)object + 252, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" const float data_103cee14;

extern "C" void fn_03bd79f8(void* p, float v) {
    if (!(data_103cee14 > v))
        *(float*)((char*)p + 192) = v;
}

extern "C" void fn_03bd7a10(void* p, float v) {
    if (!(data_103cee14 > v))
        *(float*)((char*)p + 196) = v;
}
