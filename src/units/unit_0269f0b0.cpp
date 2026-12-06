#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0269e994(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0269f104(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0269f148(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0269f2bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0269f2c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0269f2d4(void* p) { return false; }

extern "C" bool fn_0269f2dc(void* p) { return false; }

extern "C" bool fn_0269f2e4(void* p) { return true; }

extern "C" bool fn_0269f2ec(void* p) { return true; }

extern "C" bool fn_0269f2f4(void* p) { return false; }

extern "C" bool fn_0269f2fc(void* p) { return false; }

extern "C" bool fn_0269f304(void* p) { return true; }

extern "C" int fn_0269f5f8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0269f600(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0269f620(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0269f628(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c4f0, data_1048c4ec, data_1010c174, Token,
                            data_10485ed8, data_10486e88, data_1010c164, Token, data_10485ed0,
                            data_10486d38, data_1010c154);

extern "C" bool fn_0269f634(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
