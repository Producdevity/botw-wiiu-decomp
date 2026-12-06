#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ef254[];

extern "C" void* fn_025d3530(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ef254;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025d359c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025d35f0(void*, void*) { return true; }

extern "C" void fn_025d3888(void*) {}

extern "C" unsigned char data_100ef22c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_025d388c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef22c;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_025d3af4(void*) { return false; }

extern "C" bool fn_025d3afc(void*) { return false; }

extern "C" bool fn_025d3b04(void* p) { return true; }

extern "C" bool fn_025d3b0c(void* p) { return false; }

extern "C" bool fn_025d3b14(void* p) { return false; }

extern "C" bool fn_025d3b1c(void*) { return true; }

extern "C" void fn_025d3b24(void*) {}

extern "C" int fn_025d3b34(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025d3b3c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025d3b5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d3b64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bdc4, data_1048bdc8, data_100ef198, Token,
                            data_10485ed8, data_10486e88, data_100ef188, Token, data_10485ed0,
                            data_10486d38, data_100ef178);

extern "C" bool fn_025d3b70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
