#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10162f40[];

extern "C" void* fn_029136e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10162f40;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_02913750(void*, void*) { return true; }

extern "C" void fn_02913980(void*) {}

extern "C" unsigned char data_10162f28[];

extern "C" unsigned char data_10162f30[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02913984(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10162f28;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10162f30;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104f0ec8;

extern "C" float data_104f0ecc;

extern "C" float data_104f0ed0;

extern "C" unsigned data_104f0ed4;

extern "C" const float data_10162f38;

extern "C" const float data_10162f3c;

extern "C" void fn_029139f8() {
    data_104f0ec8 = 0;
    data_104f0ecc = data_10162f38;
    data_104f0ed0 = data_10162f3c;
    data_104f0ed4 = 0x8004efu;
}

extern "C" bool fn_02913a38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02913a44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02913a50(void*) { return false; }

extern "C" bool fn_02913a58(void*) { return false; }

extern "C" bool fn_02913a60(void* p) { return true; }

extern "C" bool fn_02913a68(void* p) { return false; }

extern "C" bool fn_02913a70(void* p) { return false; }

extern "C" bool fn_02913a78(void*) { return true; }

extern "C" void fn_02913a80(void*) {}

extern "C" int fn_02913a90(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02913a98(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02913ab8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02913ac0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd84, data_1048dd88, data_10162ef4, Token,
                            data_10485ed8, data_10486e88, data_10162ee4, Token, data_10485ed0,
                            data_10486d38, data_10162ed4);

extern "C" bool fn_02913acc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
