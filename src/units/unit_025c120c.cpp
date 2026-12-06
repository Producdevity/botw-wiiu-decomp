#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025bee8c(void* p) { return true; }

extern "C" int fn_0378db34(void*);

extern "C" int fn_02b68d54(void*, void*, float);

struct Opaque_fn_025bf414 {
    void* owner;
    unsigned char unknown_4[60];
    float* value;
};

extern "C" int fn_025bf414(void* context, void* key) {
    int result = 0;
    Opaque_fn_025bf414* object = (Opaque_fn_025bf414*)context;
    if (fn_0378db34(key)) {
        result = fn_02b68d54(object->owner, key, *object->value);
    }
    return result;
}

extern "C" bool fn_025c1444(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025c15b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025c15c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025c15d0(void* p) { return false; }

extern "C" bool fn_025c15d8(void* p) { return false; }

extern "C" bool fn_025c15e0(void* p) { return true; }

extern "C" bool fn_025c15e8(void* p) { return false; }

extern "C" bool fn_025c15f0(void* p) { return false; }

extern "C" bool fn_025c15f8(void* p) { return true; }

extern "C" int fn_025c18a8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025c18b0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025c18d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025c18d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd70, data_1048bd6c, data_100ed1cc, Token,
                            data_10485ed8, data_10486e88, data_100ed1bc, Token, data_10485ed0,
                            data_10486d38, data_100ed1ac);

extern "C" bool fn_025c18e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
