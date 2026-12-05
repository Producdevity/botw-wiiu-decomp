#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02367be0(void* p) { return true; }

extern "C" void fn_023682c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023683a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0236847c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02368488(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02368494(void* p) { return false; }

extern "C" bool fn_0236849c(void* p) { return false; }

extern "C" bool fn_023684a4(void* p) { return true; }

extern "C" bool fn_023684ac(void* p) { return false; }

extern "C" bool fn_023684b4(void* p) { return false; }

extern "C" bool fn_023684bc(void* p) { return true; }

extern "C" void* fn_023684c8(void*, void*) { return 0; }

extern "C" int fn_023684d0(const void*) { return 0; }

extern "C" bool fn_023684d8(void* p) { return true; }

extern "C" void* fn_023684e0(const void*) { return 0; }

extern "C" bool fn_023684e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023684fc(void*) {}

extern "C" void* fn_02368500(const void*, unsigned int) { return 0; }

extern "C" bool fn_02368508(void*, const void*) { return true; }
