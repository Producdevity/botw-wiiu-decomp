#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e4818[];

extern "C" void* fn_025810e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100e4818;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02581158(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025811ac(void*, void*) { return true; }

extern "C" void fn_02581628(void*) {}

extern "C" unsigned char data_100e47e0[];

extern "C" unsigned char data_100e47f0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0258162c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e47e0;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e47f0;
    }
    fn_030e9b44(self, (char*)self + 36, &key);
}

extern "C" bool fn_02581924(void*) { return false; }

extern "C" bool fn_0258192c(void*) { return false; }

extern "C" bool fn_02581934(void* p) { return true; }

extern "C" bool fn_0258193c(void* p) { return false; }

extern "C" bool fn_02581944(void* p) { return false; }

extern "C" bool fn_0258194c(void*) { return true; }

extern "C" void fn_02581954(void*) {}

extern "C" int fn_02581964(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0258196c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0258198c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02581994(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb08, data_1048bb0c, data_100e47a8, Token,
                            data_10485ed8, data_10486e88, data_100e4798, Token, data_10485ed0,
                            data_10486d38, data_100e4788);

extern "C" bool fn_025819a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
