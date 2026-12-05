#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02966288(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029662dc(void* p) { return true; }

extern "C" bool fn_02966b94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02966bd8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02966d4c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02966d58(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02966d64(void* p) { return false; }

extern "C" bool fn_02966d6c(void* p) { return false; }

extern "C" bool fn_02966d74(void* p) { return true; }

extern "C" bool fn_02966d7c(void* p) { return false; }

extern "C" bool fn_02966d84(void* p) { return false; }

extern "C" bool fn_02966d8c(void* p) { return true; }

extern "C" int fn_02967080(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02967088(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029670a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029670b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba2c, data_1048ba28, data_1016f4e4, Token,
                            data_10485ed8, data_10486e88, data_1016f4d4, Token, data_10485ed0,
                            data_10486d38, data_1016f4c4);

extern "C" bool fn_029670bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
