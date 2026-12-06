#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029e27f0(void* p) { return false; }

extern "C" bool fn_029e27f8(void* p) { return false; }

extern "C" bool fn_029e2804(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029e28f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_029e29cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct Prefix_029e2bb0 {
    unsigned char unknown_0[28];
};
struct Tail_029e2bb0 {
    unsigned char unknown_00[16];
    unsigned char handle_a[12];
    unsigned char handle_b[12];
};
struct Opaque_029e2bb0 : Prefix_029e2bb0, Tail_029e2bb0 {};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_029e2bb0(Opaque_029e2bb0* object, unsigned flags) {
    if (object) {
        if (static_cast<Tail_029e2bb0*>(object)) {
            fn_0378da14(object->handle_b);
            fn_0378da14(object->handle_a);
        }
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_029e2c10(void* p) { return true; }

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_10183f34[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029e2f04(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183f34;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}
