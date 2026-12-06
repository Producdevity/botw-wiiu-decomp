#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028ee454(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028ee4a8(void* p) { return true; }

extern "C" bool fn_028ef270(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028ef2b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028ef2f8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028ef360(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_028ef4c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ef4cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ef4d8(void* p) { return false; }

extern "C" bool fn_028ef4e0(void* p) { return false; }

extern "C" bool fn_028ef4e8(void* p) { return true; }

extern "C" bool fn_028ef4f0(void* p) { return false; }

extern "C" bool fn_028ef4f8(void* p) { return false; }

extern "C" bool fn_028ef500(void* p) { return true; }

extern "C" int fn_028efad0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028efad8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028efaf8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028efb00(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc2c, data_1048dc28, data_1015d110, Token,
                            data_10485ed8, data_10486e88, data_1015d100, Token, data_10485ed0,
                            data_10486d38, data_1015d0f0);

extern "C" bool fn_028efb0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
