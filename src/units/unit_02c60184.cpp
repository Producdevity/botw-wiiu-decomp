#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c5fc4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c5fca0(void* p) { return true; }

extern "C" bool fn_02c603ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c603b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c603c4(void* p) { return false; }

extern "C" bool fn_02c603cc(void* p) { return false; }

extern "C" bool fn_02c603d4(void* p) { return true; }

extern "C" bool fn_02c603dc(void* p) { return false; }

extern "C" bool fn_02c603e4(void* p) { return false; }

extern "C" bool fn_02c603ec(void* p) { return true; }

extern "C" void* fn_02c603f8(void*, void*) { return 0; }

extern "C" int fn_02c60400(const void*) { return 0; }

extern "C" bool fn_02c60408(void* p) { return true; }

extern "C" void* fn_02c60410(const void*) { return 0; }

extern "C" bool fn_02c60418(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6042c(void*) {}

extern "C" void* fn_02c60430(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c605e8(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c606d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c607ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02c607c0(const unsigned char*) { return false; }
