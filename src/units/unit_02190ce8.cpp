#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03268698(void*, const void*);

extern "C" unsigned char data_1003afec[];

extern "C" void* fn_021908b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_03268698(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003afec;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_02190bbc(void*);

extern "C" void fn_03261774(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_1003afd0;

extern "C" s32 data_1003afd4;

extern "C" void fn_02190c8c(void* object) {
    fn_03261774(object);
    fn_037946f0(object, (s32)&data_1003afd4, 0, 0, 0, data_1003afd0);
    fn_02190bbc(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02190ff8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021910cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_021910e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021910ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021910f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02191104(void*) { return false; }

extern "C" bool fn_0219110c(void*) { return false; }

extern "C" bool fn_02191114(void* p) { return true; }

extern "C" bool fn_0219111c(void*, void*) { return true; }

extern "C" bool fn_02191124(void* p) { return false; }

extern "C" bool fn_0219112c(void* p) { return false; }

extern "C" bool fn_02191134(void*) { return true; }

extern "C" void fn_0219113c(void*) {}

extern "C" void* fn_02191140(void*, void*) { return 0; }

extern "C" int fn_02191148(const void*) { return 0; }

extern "C" bool fn_02191150(void*, void*, void*) { return true; }

extern "C" void* fn_02191158(const void*) { return 0; }

extern "C" bool fn_02191160(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02191174(void*) {}

extern "C" void* fn_02191178(const void*, unsigned int) { return 0; }

extern "C" bool fn_02191180(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048824c, data_10488250, data_1003af90, Pointer,
                            data_10488244, data_10488248, data_1003af80, Pointer, data_104879f8,
                            data_104879fc, data_1003af70, Token, data_10485ed4, data_10486d3c,
                            data_1003af50, Token, data_10485ed0, data_10486d38, data_1003aed8);

extern "C" bool fn_02191188(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
