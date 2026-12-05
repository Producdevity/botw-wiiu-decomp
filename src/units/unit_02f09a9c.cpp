#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02f09068(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f09150(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_02f0955c(void* p) { return (char*)p + 76; }

extern "C" void fn_02f09738(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03a2fe80(int, void*, int);

extern "C" int data_102229f8;

extern "C" int data_102229fc;

namespace {
struct Vtable {
    unsigned char padding_0[0xCC];
    void (*notify)();
};
struct Node {
    unsigned char padding_0[0x14];
    Vtable* vtable;
};
struct Holder {
    int source;
    int first;
    int second;
};
} // namespace

extern "C" void fn_02f0974c(void* arg0, int arg1) {
    if (arg1 != 0) {
        ((Holder*)arg0)->source = arg1;
        int first = fn_03a2fe80(arg1, &data_102229fc, 1);
        ((Holder*)arg0)->first = first;
        if (first != 0) {
            ((Node*)(long long)first)->vtable->notify();
        }
        int second = fn_03a2fe80(((Holder*)arg0)->source, &data_102229f8, 1);
        ((Holder*)arg0)->second = second;
        if (second != 0) {
            ((Node*)second)->vtable->notify();
        }
    }
}
