#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" unsigned short fn_03a646e0(void* p) { return *(unsigned short*)((char*)p + 82); }

extern "C" unsigned short fn_03a648a0(void* p) { return *(unsigned short*)((char*)p + 20); }

extern "C" int fn_03a64924(void* object, int value) {
    return *(int*)(*(char**)((char*)object + 44) + (value << 2));
}

extern "C" int fn_03a64934(void* object, int value) {
    return *(int*)(*(char**)((char*)object + 44) + (value << 2));
}

extern "C" int fn_03bf6334(void*, int);

extern "C" void fn_03a64a6c(int value, int other) { fn_03bf6334((void*)(value + 20), other); }

extern "C" bool fn_03bf61f4(void* context);

extern "C" bool fn_03a64a74(void* object) { return fn_03bf61f4((char*)object + 20); }

typedef int s32;

extern "C" void fn_03a73080(void*, void*, void*, void*);

extern "C" s32 fn_03a65b4c(s32 object, s32 flag, void* first, void* second) {
    if (flag == 0) {
        fn_03a73080((void*)(object + 0xC8), first, second, second);
        return 1;
    }
    return 0;
}

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_10360ea0;

extern "C" void fn_03a66920(void* self) {
    if (self != 0 || (self = fn_0308e578(0xCU)) != 0) {
        *(void**)((char*)self + 8) = &data_10360ea0;
        *(int*)((char*)self + 0) = 0x20;
        *((char*)self + 4) = 0;
    }
}

extern "C" void fn_03a669f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a66a04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a66ad8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a66bac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a71e90(void* p) { *((unsigned char*)p + 1048) = 1; }

extern "C" void fn_03a71f60(void* object, unsigned flags) {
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

extern "C" void* fn_03a71f74(void* memory, void* payload) {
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

extern "C" void fn_03a721d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a721e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a722b8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a724e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a72834(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a72914(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03acfe58(void*);

extern "C" s32 data_10361278;

namespace {
struct Instance {
    char unknown_0[8];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03a72958(void* object) {
    void* result;

    result = object;
    if (result == 0) {
        result = fn_0308e578(0x10U);
    }
    if (result != 0) {
        fn_03acfe58(result);
        ((Instance*)result)->vtable = &data_10361278;
    }
    return result;
}

extern "C" void fn_03a72a48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a72a8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a72ad0(void* p) { return true; }

extern "C" bool fn_03a72b00(void* p) { return true; }

extern "C" bool fn_03a72b0c(void* p) { return true; }

extern "C" void fn_03a72b88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a72b9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03a72bb0() { return 7; }
