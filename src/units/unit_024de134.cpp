#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024dd848(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024dd89c(void* p) { return true; }

extern "C" bool fn_024de188(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024de1cc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024de340(void* p) { return false; }

extern "C" bool fn_024de348(void* p) { return false; }

extern "C" bool fn_024de350(void* p) { return true; }

extern "C" bool fn_024de358(void* p) { return false; }

extern "C" bool fn_024de360(void* p) { return false; }

extern "C" bool fn_024de368(void* p) { return true; }

extern "C" int fn_024de65c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024de664(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024de684(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024de68c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b300, data_1048b2fc, data_100cb2d8, Token,
                            data_10485ed8, data_10486e88, data_100cb2c8, Token, data_10485ed0,
                            data_10486d38, data_100cb2b8);

extern "C" bool fn_024de698(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
