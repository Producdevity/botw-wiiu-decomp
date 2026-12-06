#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f9a30[];

extern "C" void* fn_026236b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f9a30;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0262371c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02623770(void*, void*) { return true; }

extern "C" bool fn_02623d18(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02623e8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02623e98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02623ea4(void*) { return false; }

extern "C" bool fn_02623eac(void*) { return false; }

extern "C" bool fn_02623eb4(void* p) { return true; }

extern "C" bool fn_02623ebc(void* p) { return false; }

extern "C" bool fn_02623ec4(void* p) { return false; }

extern "C" bool fn_02623ecc(void*) { return true; }

extern "C" void fn_02623ed4(void*) {}

extern "C" int fn_02624030(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02624038(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02624058(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02624060(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c034, data_1048c038, data_100f99c4, Token,
                            data_10485ed8, data_10486e88, data_100f99b4, Token, data_10485ed0,
                            data_10486d38, data_100f99a4);

extern "C" bool fn_0262406c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
