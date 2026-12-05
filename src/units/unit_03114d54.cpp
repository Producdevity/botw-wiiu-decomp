#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10281b74[];

extern "C" void* fn_031147dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10281b74;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03114840(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_03114894(void* p) { return true; }

extern "C" bool fn_0311489c(void*, void*) { return true; }

extern "C" bool fn_031148a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_031148b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_031148c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_031148cc(void*) { return false; }

extern "C" bool fn_031148d4(void*) { return false; }

extern "C" void fn_031148e0(void*) {}

extern "C" bool fn_031148e4(void* p) { return false; }

extern "C" bool fn_031148ec(void* p) { return false; }

extern "C" bool fn_031148f4(void*) { return true; }

extern "C" void fn_031148fc(void*) {}

extern "C" void* fn_03114900(void*, void*) { return 0; }

extern "C" int fn_03114908(const void*) { return 0; }

extern "C" bool fn_03114910(void*, void*, void*) { return true; }

extern "C" void* fn_03114918(const void*) { return 0; }

extern "C" bool fn_03114920(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03114934(void*) {}

extern "C" void* fn_03114938(const void*, unsigned int) { return 0; }

extern "C" bool fn_03114944(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd14, data_104925e4, data_10281b64, Token,
                            data_10485ed4, data_10486d3c, data_10281b54, Token, data_10485ed0,
                            data_10486d38, data_10281b44);

extern "C" bool fn_0311494c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int data_10281d20;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03114a08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10281d20;
    void* member = (char*)storage + 16;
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

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_10281d10[];

extern "C" void fn_03114d14(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10281d10;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1054b158;

extern "C" float data_1054b15c;

extern "C" float data_1054b160;

extern "C" unsigned data_1054b164;

extern "C" const float data_10281d18;

extern "C" const float data_10281d1c;

extern "C" void fn_03114d54() {
    data_1054b158 = 0;
    data_1054b15c = data_10281d18;
    data_1054b160 = data_10281d1c;
    data_1054b164 = 0x8004efu;
}

extern "C" void fn_03114da8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03114e90(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03114f64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03114f70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03114f7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03114f88(void* p) { return false; }

extern "C" bool fn_03114f90(void* p) { return false; }

extern "C" bool fn_03114f98(void* p) { return true; }

extern "C" bool fn_03114fa0(void* p) { return true; }

extern "C" bool fn_03114fa8(void* p) { return false; }

extern "C" bool fn_03114fb0(void* p) { return false; }

extern "C" bool fn_03114fb8(void* p) { return true; }

extern "C" void* fn_03114fc4(void*, void*) { return 0; }

extern "C" int fn_03114fcc(const void*) { return 0; }

extern "C" bool fn_03114fd4(void* p) { return true; }

extern "C" void* fn_03114fdc(const void*) { return 0; }

extern "C" bool fn_03114fe4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03114ff8(void*) {}

extern "C" void* fn_03114ffc(const void*, unsigned int) { return 0; }

extern "C" bool fn_03115004(void*, const void*) { return true; }

extern "C" void fn_031150d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_031151ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_03115200(void* p) { return true; }
