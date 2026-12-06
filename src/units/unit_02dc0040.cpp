#include "botw/byte_flags.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02dbd978(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_037e7300(int);

extern "C" void fn_02dbe1a0(int value) { fn_037e7300(value + 164); }

extern "C" void fn_03167298(void*, void*);

extern "C" void fn_037e5f68(void*);

extern "C" void fn_037fbc1c(void*);

extern "C" void* data_1046cd60;

extern "C" void fn_02dbe1a8(int base) {
    fn_037fbc1c(0);
    if (data_1046cd60 != 0) {
        fn_03167298(data_1046cd60, 0);
    }
    fn_037e5f68((void*)(base + 0xA4));
}

extern "C" void fn_037f0168(void*);

extern "C" void* data_1047c3c8;

extern "C" void fn_02dbe1f8(void) {
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
}

extern "C" unsigned int fn_037e5f50(const ByteFlags* object);

extern "C" unsigned int fn_02dbe248(char* value) {
    return fn_037e5f50((const ByteFlags*)(value + 164));
}

extern "C" void fn_02dbe424(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02dbe438(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02dbe50c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dbe5e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02dbe6dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dbe7b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_101ea8c4, Token,
                            data_10485ef8, data_10491370, data_101ea8a4, Token, data_10485ef4,
                            data_10491324, data_101ea7c4);

extern "C" bool fn_02dbe7c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_02dbe880(void* p) { return 20; }

extern "C" int fn_02dbe888(void* p) { return 4; }

extern "C" int fn_02dbe98c(void* p) { return 60; }

extern "C" int fn_02dbe994(void* p) { return 128; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037e6024(void*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_037e6024((char*)object + 0x90, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02dbec9c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" int fn_02c34550(void);

extern "C" int fn_02dbeeb0(void*);

namespace {
struct ZeroCountGate {
    char unknown_0[0x14];
    int count;
};
} // namespace

extern "C" unsigned char fn_02dbef3c(void* object) {
    int result = 0;

    if (fn_02dbeeb0(object) != 0 && static_cast<ZeroCountGate*>(object)->count == 0 &&
        fn_02c34550() == 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_02dbf1a4(void* p, unsigned v) { *(unsigned*)((char*)p + 192) = v; }

extern "C" void fn_02dbf1ac(void* p, const void* q) {
    *(unsigned*)((char*)p + 20) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_02dbf1b8(void* p, const void* q) {
    *(unsigned*)((char*)p + 24) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_02dbf21c(void* p, unsigned v) { *(unsigned*)((char*)p + 28) = v; }

extern "C" unsigned fn_02dbf224(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" void fn_02dbf22c(void* p, unsigned char v) { *((unsigned char*)p + 92) = v; }

extern "C" void fn_02dbf240(void* context);

extern "C" void fn_02dbf234(void* context);

extern "C" void fn_02dbf2f4(void* context) {
    __schedule_barrier();
    fn_02dbf240(context);
    fn_02dbf234(context);
}
