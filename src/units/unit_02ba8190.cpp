#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02ba6314(void*, const void*);

extern "C" unsigned char data_101b4f00[];

extern "C" unsigned char data_101b50e8[];

extern "C" void* fn_02ba7fdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(288);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02ba6314(storage, a);
    *(const void**)((char*)storage + 12) = data_101b4f00;
    *(const void**)((char*)storage + 20) = data_101b50e8;
    return storage;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ba8558(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ba862c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02ba8640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba864c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba8658(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba8664(void*) { return false; }

extern "C" bool fn_02ba866c(void*) { return false; }

extern "C" bool fn_02ba8674(void* p) { return true; }

extern "C" bool fn_02ba867c(void* p) { return false; }

extern "C" bool fn_02ba8684(void*) { return true; }

extern "C" void fn_02ba868c(void*) {}

extern "C" void* fn_02ba8690(void*, void*) { return 0; }

extern "C" int fn_02ba8698(const void*) { return 0; }

extern "C" bool fn_02ba86a0(void*, void*, void*) { return true; }

extern "C" void* fn_02ba86a8(const void*) { return 0; }

extern "C" bool fn_02ba86b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba86c4(void*) {}

extern "C" void* fn_02ba86c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba86d0(void*, const void*) { return true; }

extern "C" bool fn_02ba86d8(void* p) { return true; }

extern "C" bool fn_02ba86e0(void* p) { return true; }

extern "C" bool fn_02ba86e8(void* p) { return false; }

extern "C" bool fn_02ba86f0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_1048fc10, data_10490574, data_101b4ecc, Token,
                            data_1048fc08, data_1049056c, data_101b4ebc, Token, data_1048fc04,
                            data_10490568, data_101b4eac, Token, data_1048fbfc, data_1049055c,
                            data_101b4e9c, Token, data_1048fbf8, data_10490558, data_101b4e8c,
                            Token, data_1048fbdc, data_10490534, data_101b4e7c, Pointer,
                            data_10485ed4, data_10486d3c, data_101b4e6c, Token, data_10485ed0,
                            data_10486d38, data_101b4df4);

extern "C" bool fn_02ba86f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
