#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0337db5c(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 1600) = index;
}

extern "C" bool fn_03380694(int value, void* object) { return (*(int*)((char*)object + 124)) == 4; }

extern "C" void fn_0337d27c(void* context);

extern "C" void fn_0337b7f4(void* context);

extern "C" void fn_0338ae04(void* context) {
    __schedule_barrier();
    fn_0337d27c(context);
    fn_0337b7f4(context);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0338b830(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

typedef void (*Fn)(void*);

extern "C" unsigned fn_0338b94c(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" const unsigned char data_10263a00[];

extern "C" void fn_0338b988(void* object) {
    *(unsigned char*)(*(char**)object) = *(unsigned char*)data_10263a00;
}

extern "C" bool fn_0338ba4c(void* object, int value) {
    unsigned short* field = (unsigned short*)object;
    unsigned short bits = (*field & value) != 0;
    return bits;
}

extern "C" void fn_0338baa4(const float* input, float* output) {
    output[0] = input[3];
    output[1] = input[7];
    output[2] = input[11];
}

extern "C" void fn_0338bc4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0338bc60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0338bde4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0338bdf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0338be20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0338bef4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0338bfc8(void* p) { return true; }

extern "C" unsigned fn_0338c038(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" BufferedSafeString* fn_0338c040(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0338c204(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0338c2d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0338c2ec(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0338c308(const unsigned* value) { return *value; }

extern "C" bool fn_0338c320(void* p) { return false; }

extern "C" const float data_102b7278;

extern "C" float fn_0338c364(void* p) { return data_102b7278; }

extern "C" bool fn_0338c370(void* p) { return false; }

extern "C" bool fn_0338c378(void* p) { return false; }

extern "C" bool fn_0338c384(void* p) { return false; }

extern "C" bool fn_0338c38c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486b10, data_10486b0c, data_102b71a0, Token,
                            data_10485cd8, data_10485cdc, data_102b7190, Token, data_10485cd0,
                            data_10485cd4, data_102b70a0);

extern "C" bool fn_0338c4f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0338c5b0(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" void* fn_0338c5cc(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 48;
    return base;
}
