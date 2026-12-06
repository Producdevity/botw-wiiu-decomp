#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03c4bdc4(void* object, unsigned flags);

extern "C" void fn_03a360f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c4bdc4, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03c4d230(void*, void*, void*, void*);

extern "C" unsigned char data_1035ce70[];

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[8];
    unsigned char* vtable;
};
} // namespace

extern "C" void* fn_03a36144(void* memory, void* first, void* second, void* third) {
    VtableAssignTarget* self = static_cast<VtableAssignTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableAssignTarget*>(fn_0308e578(0xD8));
    }
    if (self != 0) {
        fn_03c4d230(self, first, second, third);
        self->vtable = data_1035ce70;
    }
    return self;
}

// TYPE-UNRESOLVED size

extern "C" void* fn_03c4d6e0(void*, const void*);

extern "C" void* fn_03a361c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(216);
        if (!storage)
            return storage;
    }
    fn_03c4d6e0(storage, arg);
    *(const void**)((char*)storage + 8) = data_1035ce70;
    return storage;
}

extern "C" void fn_03c4d9c8(void* object, unsigned flags);

extern "C" void fn_03a362a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c4d9c8, 0, 0>(object, release_flags);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a36bc4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a36c98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a36d94(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a36e68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a36fdc(unsigned char* output, const unsigned char* input) {
    output[0] = input[8];
    output[1] = input[9];
    output[2] = input[10];
    output[3] = input[11];
}

extern "C" void fn_03a37b04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a3876c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a38840(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a3893c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a38a10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a38a24(void*) {}

extern "C" unsigned* fn_03a38bf4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0;
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_03a38c34(void* self, int first, int second) {
    if (self != 0 || (self = fn_0308e578(8)) != 0) {
        *(int*)((char*)self + 0) = second;
        *(int*)((char*)self + 4) = first;
    }
}

namespace {
struct Pair {
    int first;
    int second;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03a38d4c(void* dest, void* src) {
    Pair* out = (Pair*)dest;
    if (out != 0 || (out = (Pair*)fn_0308e578(8U)) != 0) {
        const Pair* in = (const Pair*)src;
        out->first = in->first;
        out->second = in->second;
    }
}

extern "C" void fn_03a38d9c(unsigned int* output, const unsigned int* input) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_03a397a0(void* object) {
    *(int*)((char*)object + 40) = (*(int*)((char*)object + 40)) - 1;
}

extern "C" void fn_03a397ec(void* object) {
    *(int*)((char*)object + 40) = (*(int*)((char*)object + 40)) - 1;
}

extern "C" void fn_03a3a140(void*, void*, void*, void*, void*, void*) {}

extern "C" int fn_03a3a410(int value, int index, void* object, int count, int extra) {
    *(int*)((char*)object + 4) = extra;
    return 0;
}

extern "C" int fn_03a3a41c(int value, int index, void* object, int count, int extra) {
    *(int*)((char*)object + 4) = extra;
    return 0;
}

extern "C" unsigned char fn_03a3ac04(char* self) {
    return *(unsigned char*)(self + 54) * *(unsigned char*)(self + 53) / 255;
}

extern "C" unsigned char fn_03a3ac34(char* self) {
    return *(unsigned char*)(self + 55) * *(unsigned char*)(self + 53) / 255;
}

extern "C" int fn_03a3adc4(int value, int index, void* object, int count, int extra) {
    *(int*)((char*)object + 4) = extra;
    return 1;
}

extern "C" void fn_03a3b258(unsigned value, void* object, void* other) {
    *(unsigned short*)object = 0;
    unsigned short* field = (unsigned short*)other;
    *field = 0;
}

extern "C" const float data_1035d2d0;

extern "C" float fn_03a3b2b8(void* p) { return data_1035d2d0; }

extern "C" const float data_1035d2ac;

extern "C" float fn_03a3b2c4(void* p) { return data_1035d2ac; }

extern "C" const float data_1035d2a8;

extern "C" float fn_03a3b2d0(void* p) { return data_1035d2a8; }

extern "C" float fn_03a3b2dc(void* p) { return data_1035d2a8; }

extern "C" float fn_03a3b2e8(void* p) { return data_1035d2ac; }
