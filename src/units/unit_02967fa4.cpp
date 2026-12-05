#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0296723c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02967290(void* p) { return true; }

extern "C" bool fn_029681cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02968210(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02968384(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02968390(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0296839c(void* p) { return false; }

extern "C" bool fn_029683a4(void* p) { return false; }

extern "C" bool fn_029683ac(void* p) { return true; }

extern "C" bool fn_029683b4(void* p) { return false; }

extern "C" bool fn_029683bc(void* p) { return false; }

extern "C" bool fn_029683c4(void* p) { return true; }

extern "C" int fn_029686b8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029686c0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029686e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029686e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1bc, data_1048e1b8, data_1016f6e4, Token,
                            data_10485ed8, data_10486e88, data_1016f6d4, Token, data_10485ed0,
                            data_10486d38, data_1016f6c4);

extern "C" bool fn_0296885c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
