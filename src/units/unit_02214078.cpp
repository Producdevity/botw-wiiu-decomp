#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_02213a70(void* p) { return *(float*)(*(char**)((char*)p + 40) + 0); }

extern "C" int data_100562a0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02213a7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100562a0;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" unsigned char data_10056278[];

extern "C" unsigned char data_1005627c[];

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02214004(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10056278;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005627c;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02214388(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0221445c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02214470(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221447c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02214488(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02214494(void* p) { return false; }

extern "C" bool fn_0221449c(void* p) { return false; }

extern "C" bool fn_022144a4(void* p) { return true; }

extern "C" bool fn_022144ac(void* p) { return false; }

extern "C" bool fn_022144b4(void* p) { return false; }

extern "C" bool fn_022144bc(void* p) { return true; }

extern "C" void* fn_022144c8(void*, void*) { return 0; }

extern "C" int fn_022144d0(const void*) { return 0; }

extern "C" bool fn_022144d8(void* p) { return true; }

extern "C" void* fn_022144e0(const void*) { return 0; }

extern "C" bool fn_022144e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022144fc(void*) {}

extern "C" void* fn_02214500(const void*, unsigned int) { return 0; }

extern "C" bool fn_02214508(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488c40, data_10488c44, data_100561a8, Token,
                            data_10485ed4, data_10486d3c, data_10056198, Token, data_10485ed0,
                            data_10486d38, data_10056188);

extern "C" bool fn_02214510(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
