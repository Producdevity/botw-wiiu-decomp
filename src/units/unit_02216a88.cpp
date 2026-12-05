#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02217618(void*, const void*);

extern "C" unsigned char data_10056d2c[];

extern "C" void* fn_0221681c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02217618(storage, a);
    *(const void**)((char*)storage + 12) = data_10056d2c;
    *(unsigned*)((char*)storage + 88) = 0;
    *(unsigned*)((char*)storage + 92) = 0;
    return storage;
}

extern "C" void fn_022176f0(void* object, unsigned flags);

extern "C" void fn_0221688c(void* object, unsigned flags) {
    teardown::destroy<fn_022176f0, 0, 0>(object, flags);
}

extern "C" void fn_02217c54(void* object);

extern "C" void fn_022177b0(void* object);

extern "C" void fn_022169d8(void* object) {
    __schedule_barrier();
    fn_02217c54(object);
    fn_022177b0(object);
}

extern "C" unsigned char data_10056d18[];

extern "C" unsigned char data_10056d10[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022177b4(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02216a0c(void* self) {
    SafeString key;
    if (true) {
        fn_022177b4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10056d18;
        fn_030e9b44(self, (char*)self + 88, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10056d10;
    }
    fn_030e9b44(self, (char*)self + 92, &key);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02216bc4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02216c98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02216cac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02216cb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02216cc4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02216cd0(void*) { return false; }

extern "C" bool fn_02216cd8(void*) { return false; }

extern "C" bool fn_02216ce0(void* p) { return true; }

extern "C" bool fn_02216ce8(void* p) { return false; }

extern "C" bool fn_02216cf0(void* p) { return false; }

extern "C" bool fn_02216cf8(void*) { return true; }

extern "C" void fn_02216d00(void*) {}

extern "C" void* fn_02216d04(void*, void*) { return 0; }

extern "C" int fn_02216d0c(const void*) { return 0; }

extern "C" bool fn_02216d14(void*, void*, void*) { return true; }

extern "C" void* fn_02216d1c(const void*) { return 0; }

extern "C" bool fn_02216d24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02216d38(void*) {}

extern "C" void* fn_02216d3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02216d44(void*, const void*) { return true; }

extern "C" bool fn_02216d4c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488c98, data_10488c9c, data_10056c98, Pointer,
                            data_104889c8, data_104889cc, data_10056c88, Pointer, data_10488978,
                            data_1048897c, data_10056c78, Token, data_10485ed4, data_10486d3c,
                            data_10056c68, Token, data_10485ed0, data_10486d38, data_10056c58);

extern "C" bool fn_02216d54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
