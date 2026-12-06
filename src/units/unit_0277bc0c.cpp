#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0277a06c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0277a1b4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0277a208(void* p) { return true; }

extern "C" bool fn_0277bc60(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0277bdd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0277bde0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0277bdec(void* p) { return false; }

extern "C" bool fn_0277bdf4(void* p) { return false; }

extern "C" bool fn_0277bdfc(void* p) { return true; }

extern "C" bool fn_0277be04(void* p) { return false; }

extern "C" bool fn_0277be0c(void* p) { return false; }

extern "C" bool fn_0277be14(void* p) { return true; }

extern "C" int fn_0277bf78(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0277bf80(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0277bfa0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0277bfa8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cd04, data_1048cd00, data_1012ac90, Token,
                            data_10485ed8, data_10486e88, data_1012ac80, Token, data_10485ed0,
                            data_10486d38, data_1012ac70);

extern "C" bool fn_0277bfb4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
