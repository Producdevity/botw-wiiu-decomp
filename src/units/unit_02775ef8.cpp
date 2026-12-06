#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027758d8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02776120(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02776270(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0277627c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02776288(void* p) { return false; }

extern "C" bool fn_02776290(void* p) { return false; }

extern "C" bool fn_02776298(void* p) { return true; }

extern "C" bool fn_027762a0(void* p) { return false; }

extern "C" bool fn_027762a8(void* p) { return false; }

extern "C" bool fn_027762b0(void* p) { return true; }

extern "C" int fn_02776458(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02776460(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02776480(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02776488(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ccf4, data_1048ccf8, data_1012a484, Token,
                            data_10485ed8, data_10486e88, data_1012a474, Token, data_10485ed0,
                            data_10486d38, data_1012a464);

extern "C" bool fn_02776494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
