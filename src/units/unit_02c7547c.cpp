#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c740c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c7411c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02c74124(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void* storage, const void* arg);

extern "C" unsigned char data_101cb3c0[];

extern "C" void* fn_02c74128(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cb3c0;
    {
        char* m1 = (char*)storage + 20;
        if (!m1)
            m1 = (char*)fn_0308e578(36);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
            *(unsigned*)(m1 + 28) = 0;
            *(unsigned*)(m1 + 32) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 56;
        if (!m2)
            m2 = (char*)fn_0308e578(16);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
            *(unsigned*)(m2 + 12) = 0;
        }
    }
    return storage;
}

extern "C" void fn_02c756b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c757a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02c75874(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c75880(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7588c(void* p) { return false; }

extern "C" bool fn_02c75894(void* p) { return false; }

extern "C" bool fn_02c7589c(void* p) { return true; }

extern "C" bool fn_02c758a4(void* p) { return true; }

extern "C" bool fn_02c758ac(void* p) { return false; }

extern "C" bool fn_02c758b4(void* p) { return false; }

extern "C" bool fn_02c758bc(void* p) { return true; }

extern "C" void* fn_02c758c8(void*, void*) { return 0; }

extern "C" int fn_02c758d0(const void*) { return 0; }

extern "C" bool fn_02c758d8(void* p) { return true; }

extern "C" void* fn_02c758e0(const void*) { return 0; }

extern "C" bool fn_02c758e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c758fc(void*) {}

extern "C" void* fn_02c75900(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c75908(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fea8, data_10490f24, data_101cb2a8, Pointer,
                            data_1048999c, data_104899a0, data_101cb298, Pointer, data_10487130,
                            data_10487158, data_101cb220, Token, data_10485ed4, data_10486d3c,
                            data_101cb210, Token, data_10485ed0, data_10486d38, data_101cb200);

extern "C" bool fn_02c75910(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
