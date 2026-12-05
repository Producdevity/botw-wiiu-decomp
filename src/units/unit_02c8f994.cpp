#include "botw/buffered_safe_string.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c8e830(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c8e904(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cef54[];

extern "C" void* fn_02c8e9d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101cef54;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101cef3c[];

extern "C" unsigned char data_101cef2c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c8f920(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cef3c;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cef2c;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02c8fbbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c8fbc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8fbd4(void*) { return false; }

extern "C" bool fn_02c8fbdc(void*) { return false; }

extern "C" bool fn_02c8fbe4(void* p) { return true; }

extern "C" bool fn_02c8fbec(void*, void*) { return true; }

extern "C" bool fn_02c8fbf4(void* p) { return false; }

extern "C" bool fn_02c8fbfc(void* p) { return false; }

extern "C" bool fn_02c8fc04(void*) { return true; }

extern "C" void fn_02c8fc0c(void*) {}

extern "C" void* fn_02c8fc10(void*, void*) { return 0; }

extern "C" int fn_02c8fc18(const void*) { return 0; }

extern "C" bool fn_02c8fc20(void*, void*, void*) { return true; }

extern "C" void* fn_02c8fc28(const void*) { return 0; }

extern "C" bool fn_02c8fc30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8fc44(void*) {}

extern "C" void* fn_02c8fc48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8fc50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff08, data_10490fa8, data_101ceee8, Pointer,
                            data_1048999c, data_104899a0, data_101ceed8, Pointer, data_10487130,
                            data_10487158, data_101ceec8, Token, data_10485ed4, data_10486d3c,
                            data_101ceeb8, Token, data_10485ed0, data_10486d38, data_101ceea8);

extern "C" bool fn_02c8fc68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
