#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cc2044(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cc2098(const unsigned char*) { return false; }

extern "C" void fn_02cc20a0(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d657c[];

extern "C" void* fn_02cc20a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d657c;
    return storage;
}

extern "C" void fn_02cc2108(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02cc2290(void*, void*) { return true; }

extern "C" void fn_02cc24d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02cc25c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02cc2694(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cc26a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cc26ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02cc26b8(void*) { return false; }

extern "C" bool fn_02cc26c0(void*) { return false; }

extern "C" bool fn_02cc26c8(void* p) { return false; }

extern "C" bool fn_02cc26d0(void* p) { return false; }

extern "C" bool fn_02cc26d8(void*) { return true; }

extern "C" void fn_02cc26e0(void*) {}

extern "C" void* fn_02cc26e4(void*, void*) { return 0; }

extern "C" int fn_02cc26ec(const void*) { return 0; }

extern "C" bool fn_02cc26f4(void*, void*, void*) { return true; }

extern "C" void* fn_02cc26fc(const void*) { return 0; }

extern "C" bool fn_02cc2704(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cc2718(void*) {}

extern "C" void* fn_02cc271c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cc2724(void*, const void*) { return true; }

extern "C" void fn_02cc2730(void*) {}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffe4, data_10491084, data_101d6558, Pointer,
                            data_1048999c, data_104899a0, data_101d6548, Pointer, data_10487130,
                            data_10487158, data_101d64d0, Token, data_10485ed4, data_10486d3c,
                            data_101d64c0, Token, data_10485ed0, data_10486d38, data_101d64b0);

extern "C" bool fn_02cc2734(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
