#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023e5658(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023e566c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023e5688(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023e575c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023da9d8(void*, const void*);

extern "C" unsigned char data_100a61b0[];

extern "C" void* fn_023e5830(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_023da9d8(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a61b0;
    return storage;
}

extern "C" void fn_023daaf0(void* object, unsigned flags);

extern "C" void fn_023e5894(void* object, unsigned flags) {
    teardown::destroy<fn_023daaf0, 0, 0>(object, flags);
}

extern "C" unsigned data_104c3af0;

extern "C" float data_104c3af4;

extern "C" float data_104c3af8;

extern "C" unsigned data_104c3afc;

extern "C" const float data_100a61a8;

extern "C" const float data_100a61ac;

extern "C" void fn_023e58fc() {
    data_104c3af0 = 0;
    data_104c3af4 = data_100a61a8;
    data_104c3af8 = data_100a61ac;
    data_104c3afc = 0x8004efu;
}

extern "C" bool fn_023e593c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023e5948(void*) { return false; }

extern "C" bool fn_023e5950(void*) { return false; }

extern "C" bool fn_023e5958(void* p) { return true; }

extern "C" bool fn_023e5960(void* p) { return false; }

extern "C" bool fn_023e5968(void* p) { return false; }

extern "C" bool fn_023e5970(void*) { return true; }

extern "C" void fn_023e5978(void*) {}

extern "C" void* fn_023e597c(void*, void*) { return 0; }

extern "C" int fn_023e5984(const void*) { return 0; }

extern "C" bool fn_023e598c(void*, void*, void*) { return true; }

extern "C" void* fn_023e5994(const void*) { return 0; }

extern "C" bool fn_023e599c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e59b0(void*) {}

extern "C" void* fn_023e59b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e59bc(void*, const void*) { return true; }

extern "C" bool fn_023e59c4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a820, data_1048a824, data_100a6198, Pointer,
                            data_1048a7cc, data_1048a7c8, data_100a6188, Pointer, data_10485ed4,
                            data_10486d3c, data_100a6178, Pointer, data_10485ed0, data_10486d38,
                            data_100a6168);

extern "C" bool fn_023e59e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
