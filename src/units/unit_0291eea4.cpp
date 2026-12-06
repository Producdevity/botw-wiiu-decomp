#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101658f0[];

extern "C" void* fn_0291eae4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101658f0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0291eb48(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0291eef8(void*) { return false; }

extern "C" bool fn_0291ef00(void*) { return false; }

extern "C" bool fn_0291ef08(void* p) { return true; }

extern "C" bool fn_0291ef10(void*, void*) { return true; }

extern "C" void fn_0291ef18(void*) {}

extern "C" bool fn_0291ef20(void* p) { return false; }

extern "C" bool fn_0291ef28(void* p) { return false; }

extern "C" bool fn_0291ef30(void*) { return true; }

extern "C" void fn_0291ef38(void*) {}

extern "C" int fn_0291ef48(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0291ef50(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0291ef70(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291ef78(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048de70, data_1048de6c, data_101658bc, Token,
                            data_10485ed8, data_10486e88, data_101658ac, Token, data_10485ed0,
                            data_10486d38, data_1016589c);

extern "C" bool fn_0291ef84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
