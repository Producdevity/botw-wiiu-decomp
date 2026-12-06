#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_022684b8(const unsigned char*) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022684c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_022685e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02268638(void* object);

extern "C" void fn_02266cc4(void* object, void* other);

namespace {
struct SignedFlagOwner {
    char unknown_0[0x38];
    signed char flag;
};
} // namespace

extern "C" void fn_022686d4(void* object, void* other) {
    fn_02268638(object);
    static_cast<SignedFlagOwner*>(object)->flag = 0;
    fn_02266cc4(object, other);
}

extern "C" unsigned char data_10066988[];

extern "C" unsigned char data_10066990[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02266eb0(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02268c28(void* self) {
    SafeString key;
    if (true) {
        fn_02266eb0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10066988;
        fn_030e9aa8(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10066990;
    }
    fn_030e9aa8(self, (char*)self + 48, &key);
}

extern "C" void fn_02268ea0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02268f88(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" bool fn_0226905c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02269068(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02269074(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02269080(void* p) { return false; }

extern "C" bool fn_02269088(void* p) { return false; }

extern "C" bool fn_02269090(void* p) { return true; }

extern "C" bool fn_02269098(void* p) { return false; }

extern "C" bool fn_022690a0(void* p) { return false; }

extern "C" bool fn_022690a8(void* p) { return true; }

extern "C" void* fn_022690b4(void*, void*) { return 0; }

extern "C" int fn_022690bc(const void*) { return 0; }

extern "C" bool fn_022690c4(void* p) { return true; }

extern "C" void* fn_022690cc(const void*) { return 0; }

extern "C" bool fn_022690d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022690e8(void*) {}

extern "C" void* fn_022690ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_022690f4(void*, const void*) { return true; }
