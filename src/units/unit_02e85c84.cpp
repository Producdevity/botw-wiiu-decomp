#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct OwnedBuffer;

extern "C" void fn_0308ead0(OwnedBuffer*);

extern "C" s32 data_1021837c;

namespace {
struct VtableBufferDestroyTarget {
    char unknown_0[0x74];
    s32* vtable;
};
} // namespace

extern "C" void fn_02e834f8(void* object, s32 flags) {
    if (object != 0) {
        static_cast<VtableBufferDestroyTarget*>(object)->vtable = &data_1021837c;
        fn_0308ead0((OwnedBuffer*)((char*)object + 0x2C));
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct InferredInner {
    unsigned char unknown_0[12];
    float value;
};

struct InferredObject {
    unsigned char unknown_0[40];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_02e842d0(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned char data_10469874;

extern "C" void fn_02e84e80(int value) { data_10469874 = value; }

extern "C" unsigned char data_10469875;

extern "C" void fn_02e858cc(int value) { data_10469875 = value; }

extern "C" void fn_02e86038(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e8604c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02e86060(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02e86134(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02e8621c(void* p) { return false; }

extern "C" int fn_02e8622c(void* p) { return 5; }

extern "C" const float data_1021833c;

extern "C" float fn_02e86234(void* p) { return data_1021833c; }

extern "C" {
extern unsigned char data_10469875;
}

extern "C" unsigned char fn_02e86240(void) { return data_10469875; }

extern "C" int fn_02e8624c(void* p) { return 10; }

extern "C" const float data_10218344;

extern "C" float fn_02e86254(void* p) { return data_10218344; }
