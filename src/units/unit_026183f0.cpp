#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100f78f4;

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02616778(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100f78f4;
    void* member = (char*)storage + 32;
    if (!member) {
        member = fn_0308e578(36);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
        *(unsigned*)((char*)member + 28) = 0;
        *(unsigned*)((char*)member + 32) = 0;
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261681c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02616870(void* p) { return true; }

extern "C" bool fn_02618444(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026185b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026185c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026185d0(void* p) { return false; }

extern "C" bool fn_026185d8(void* p) { return false; }

extern "C" bool fn_026185e0(void* p) { return true; }

extern "C" bool fn_026185e8(void* p) { return false; }

extern "C" bool fn_026185f0(void* p) { return false; }

extern "C" bool fn_026185f8(void* p) { return true; }

extern "C" int fn_0261875c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02618764(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02618784(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261878c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bfac, data_1048bfb0, data_100f77b8, Token,
                            data_10485ed8, data_10486e88, data_100f77a8, Token, data_10485ed0,
                            data_10486d38, data_100f7798);

extern "C" bool fn_02618798(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
