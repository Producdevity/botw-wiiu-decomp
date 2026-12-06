#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1014e848[];

extern "C" void* fn_0288c6cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1014e848;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0288c730(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0288c784(void*, void*) { return true; }

extern "C" bool fn_0288c9c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0288c9cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0288c9d8(void*) { return false; }

extern "C" bool fn_0288c9e0(void*) { return false; }

extern "C" bool fn_0288c9e8(void* p) { return true; }

extern "C" bool fn_0288c9f0(void* p) { return false; }

extern "C" bool fn_0288c9f8(void* p) { return false; }

extern "C" bool fn_0288ca00(void*) { return true; }

extern "C" void fn_0288ca08(void*) {}

extern "C" int fn_0288ca18(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0288ca20(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0288ca40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288ca48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d8a0, data_1048d8a4, data_1014e818, Token,
                            data_10485ed8, data_10486e88, data_1014e808, Token, data_10485ed0,
                            data_10486d38, data_1014e7f8);

extern "C" bool fn_0288ca54(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
