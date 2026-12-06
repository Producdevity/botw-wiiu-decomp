#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0264b690(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0264b79c(void* p) { return true; }

extern "C" bool fn_0264c124(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0264c168(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0264c2dc(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0264c2e8(void* p) { return false; }

extern "C" bool fn_0264c2f0(void* p) { return false; }

extern "C" bool fn_0264c2f8(void* p) { return true; }

extern "C" bool fn_0264c300(void* p) { return false; }

extern "C" bool fn_0264c308(void* p) { return false; }

extern "C" bool fn_0264c310(void* p) { return true; }

extern "C" int fn_0264c604(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0264c60c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0264c62c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0264c634(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c198, data_1048c19c, data_100ff6a0, Token,
                            data_10485ed8, data_10486e88, data_100ff690, Token, data_10485ed0,
                            data_10486d38, data_100ff680);

extern "C" bool fn_0264c640(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
