#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_0246bc00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0246bce8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0246bdbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246bdc8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246bdd4(void* p) { return false; }

extern "C" bool fn_0246bddc(void* p) { return false; }

extern "C" bool fn_0246bde4(void* p) { return true; }

extern "C" bool fn_0246bdec(void* p) { return false; }

extern "C" bool fn_0246bdf4(void* p) { return false; }

extern "C" bool fn_0246bdfc(void* p) { return true; }

extern "C" void* fn_0246be08(void*, void*) { return 0; }

extern "C" int fn_0246be10(const void*) { return 0; }

extern "C" bool fn_0246be18(void* p) { return true; }

extern "C" void* fn_0246be20(const void*) { return 0; }

extern "C" bool fn_0246be28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246be3c(void*) {}

extern "C" void* fn_0246be40(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246be48(void*, const void*) { return true; }

extern "C" void fn_0246b590(void* object);

extern "C" void* fn_0246c0e8(void* object) {
    fn_0246b590(object);
    return static_cast<char*>(object) + 152;
}
