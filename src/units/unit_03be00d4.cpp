#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" char* fn_03bdd5b0(char* self, int index) {
    if (*(int*)self == 0)
        return 0;
    return *(char**)(self + 4) + index * 16;
}

extern "C" bool fn_03bde148(char** self) {
    char* target = *self;
    if (!target)
        return false;
    return *(int*)(target + 60) != 0;
}

extern "C" bool fn_03bde168(char** self) {
    char* target = *self;
    if (!target)
        return false;
    return *(int*)(target + 64) != 0;
}

namespace {
struct Header {
    char unknown_0[6];
    unsigned short version;
    char unknown_8[0xC];
    int offsetA;
    int offsetB;
};
} // namespace

extern "C" void* fn_03bde8d4(void** holder) {
    unsigned short version;
    Header* header;

    header = (Header*)*holder;
    if (header != 0) {
        version = header->version;
        if (version >= 0x300U) {
            return (char*)header + header->offsetB + 8;
        }
        if (version == 0x100) {
            return (char*)header + header->offsetA + 8;
        }
        return 0;
    }
    return 0;
}

extern "C" void fn_03bdf1b4(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03be0214(void* object, unsigned flags) {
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

extern "C" void* fn_03be0228(void* memory, void* payload) {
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

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" int fn_03be0278(BufferedSafeString* self, const SafeString* source, int copyLength) {
    char* destination = self->string;
    const char* text = safe_string_cstr(source);
    if (destination == text)
        return 0;
    if (copyLength < 0)
        copyLength = safe_string_length(source);
    int size = self->size;
    if (copyLength >= size)
        copyLength = size - 1;
    fn_0434bff8((int)destination, (int)text, copyLength, 0);
    destination[copyLength] = data_10263a00[0];
    return copyLength;
}

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_104974b4, data_104974b8, data_103cf270,
                                    Pointer, data_10485ef8, data_10491370, data_103cf1b8, Pointer,
                                    data_10485ef4, data_10491324, data_103cf130);

extern "C" bool fn_03be04e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_03be05d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03be05e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03be06b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03be06cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03be06e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03be07b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03be0888(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03be0978(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 0);
    if (inner == 0) {
        return 0;
    }
    return *(int*)(inner + 8);
}

extern "C" void fn_03be100c(void*, void*) {}

extern "C" int fn_03be1010() { return 1; }

extern "C" void fn_03be1018(void*, void*) {}

extern "C" void fn_03be101c() {}

extern "C" void fn_03be1020() {}

extern "C" void fn_03c6fdb4(int, int, int);

extern "C" void fn_03be19b4(int value, int index) { fn_03c6fdb4(value + 44, value + 92, index); }

extern "C" void fn_0308e808(struct ListLink*);

extern "C" int fn_0308e978(void*, int);

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct Owner {
    char unknown_0[0x6C];
    char list;
    char unknown_6d[7];
    int count;
    int linkOffset;
    char lock;
};
} // namespace

extern "C" void fn_03be1d4c(void* object, void* node) {
    void* lock;
    if (node != 0) {
        lock = &((Owner*)object)->lock;
        fn_030bb668(lock);
        if (fn_0308e978(&((Owner*)object)->list,
                        (int)((char*)node + ((Owner*)object)->linkOffset)) >= 0) {
            fn_0308e808((ListLink*)((char*)node + ((Owner*)object)->linkOffset));
            ((Owner*)object)->count -= 1;
        }
        fn_030bb69c(lock);
    }
}

extern "C" bool fn_03be1dd4(void* p) { return false; }

extern "C" const float data_103cf3d0;

extern "C" void fn_03be1ef8(void* p, float v) {
    if (!(data_103cf3d0 > v))
        *(float*)((char*)p + 196) = v;
}

extern "C" void fn_03be2504(void* p, const void* q) {
    *(float*)((char*)p + 184) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 188) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 192) = *(const float*)((const char*)q + 8);
}

extern "C" float data_103cf490;

namespace {
struct Output {
    char unknown_0[0xB8];
    float x;
    float y;
    float z;
};
} // namespace

extern "C" void fn_03be2618(char* object, float* values) {
    float min = data_103cf490;
    if (!(min > values[0]) && !(min > values[1]) && !(min > values[2])) {
        ((Output*)object)->x = values[0];
        ((Output*)object)->y = values[1];
        ((Output*)object)->z = values[2];
    }
}

extern "C" const float data_103cf548;

extern "C" void fn_03be2a9c(void* p, float v) {
    if (!(data_103cf548 > v))
        *(float*)((char*)p + 196) = v;
}

extern "C" void fn_03be3150(void* p, const void* q) {
    *(float*)((char*)p + 184) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 188) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 192) = *(const float*)((const char*)q + 8);
}

extern "C" void fn_03be3b24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03be3b38(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03be3c0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03be3ce0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03be41c4(void* p, const void* q) {
    *(float*)((char*)p + 184) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 188) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 192) = *(const float*)((const char*)q + 8);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_103cf7f0;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_03be41e0(void* storage, s32 value) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = value;
        object->vtable = &data_103cf7f0;
    }
}

extern "C" const float data_103cf804;

extern "C" void fn_03be49cc(void* p, float v) {
    if (!(data_103cf804 > v))
        *(float*)((char*)p + 184) = v;
}

extern "C" void fn_03be4f24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03be5014(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03be50e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03be51bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_103cf9b8;

extern "C" void fn_03be5998(void* p, float v) {
    if (!(data_103cf9b8 > v))
        *(float*)((char*)p + 16) = v;
}

extern "C" void fn_03be59b0(void* p, const void* q) {
    *(unsigned*)((char*)p + 8) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_03be5c10(void* p) { *(int*)((char*)p + 4) = 4; }

extern "C" void* fn_03c24868(void* context);

extern "C" bool fn_04348b30(void* context);

extern "C" bool fn_03be600c(void* context) { return fn_04348b30(fn_03c24868(context)); }
