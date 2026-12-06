#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026a70a8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned data_104ddb88;

extern "C" float data_104ddb8c;

extern "C" float data_104ddb90;

extern "C" unsigned data_104ddb94;

extern "C" const float data_1010dba8;

extern "C" const float data_1010dbac;

extern "C" void fn_026a77e4() {
    data_104ddb88 = 0;
    data_104ddb8c = data_1010dba8;
    data_104ddb90 = data_1010dbac;
    data_104ddb94 = 0x8004efu;
}

extern "C" bool fn_026a7824(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026a7868(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026a79dc(void* p) { return false; }

extern "C" bool fn_026a79e4(void* p) { return false; }

extern "C" bool fn_026a79ec(void* p) { return true; }

extern "C" bool fn_026a79f4(void* p) { return true; }

extern "C" bool fn_026a79fc(void* p) { return false; }

extern "C" bool fn_026a7a04(void* p) { return false; }

extern "C" bool fn_026a7a0c(void* p) { return true; }

extern "C" int fn_026a7d00(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026a7d08(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026a7d28(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a7d30(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c564, data_1048c568, data_1010db08, Token,
                            data_10485ed8, data_10486e88, data_1010daf8, Token, data_10485ed0,
                            data_10486d38, data_1010dae8);

extern "C" bool fn_026a7d3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
