#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0262f95c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0262f9b0(void* p) { return true; }

extern "C" bool fn_02630f08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02630f4c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026310c0(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_026310cc(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_026310d8(void* p) { return false; }

extern "C" bool fn_026310e0(void* p) { return false; }

extern "C" bool fn_026310e8(void* p) { return true; }

extern "C" bool fn_026310f0(void* p) { return false; }

extern "C" bool fn_026310f8(void* p) { return false; }

extern "C" bool fn_02631100(void* p) { return true; }

extern "C" int fn_026313f4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026313fc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0263141c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02631424(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c0b0, data_1048c0ac, data_100fb880, Token,
                            data_10485ed8, data_10486e88, data_100fb870, Token, data_10485ed0,
                            data_10486d38, data_100fb860);

extern "C" bool fn_02631430(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
