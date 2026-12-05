#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100bca84[];

extern "C" const float data_100bca18;

extern "C" void* fn_02463ce4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100bca84;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    {
        char* m1 = (char*)storage + 28;
        if (!m1)
            m1 = (char*)fn_0308e578(8);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 36;
        if (!m2)
            m2 = (char*)fn_0308e578(8);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
        }
    }
    *(float*)((char*)storage + 44) = data_100bca18;
    *(unsigned*)((char*)storage + 48) = 4;
    return storage;
}

extern "C" unsigned char data_100bca4c[];

extern "C" unsigned char data_100bca5c[];

extern "C" unsigned char data_100bca6c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_02464f10(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100bca5c;
            key.string = (const char*)data_100bca4c;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bca6c;
    }
    last_ref = key_ref;
    fn_030e9ff4(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104c8f80;

extern "C" float data_104c8f84;

extern "C" float data_104c8f88;

extern "C" unsigned data_104c8f8c;

extern "C" const float data_100bca30;

extern "C" const float data_100bca80;

extern "C" void fn_02464fa4() {
    data_104c8f80 = 0;
    data_104c8f84 = data_100bca30;
    data_104c8f88 = data_100bca80;
    data_104c8f8c = 0x8004efu;
}

extern "C" void fn_02464fe4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02464ff8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0246500c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_024651d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_024652a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024652b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024652bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024652c8(void* p) { return false; }

extern "C" bool fn_024652d0(void* p) { return false; }

extern "C" bool fn_024652d8(void* p) { return true; }

extern "C" bool fn_024652e0(void* p) { return false; }

extern "C" bool fn_024652e8(void* p) { return false; }

extern "C" bool fn_024652f0(void* p) { return true; }

extern "C" void* fn_024652fc(void*, void*) { return 0; }

extern "C" int fn_02465304(const void*) { return 0; }

extern "C" bool fn_0246530c(void* p) { return true; }

extern "C" void* fn_02465314(const void*) { return 0; }

extern "C" bool fn_0246531c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02465330(void*) {}

extern "C" void* fn_02465334(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246533c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aff8, data_1048affc, data_100bc970, Token,
                            data_10485ed4, data_10486d3c, data_100bc960, Token, data_10485ed0,
                            data_10486d38, data_100bc950);

extern "C" bool fn_02465344(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
