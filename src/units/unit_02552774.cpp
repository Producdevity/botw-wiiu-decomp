#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02551d1c(void* p) { return (char*)p + 40; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02551db8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02551e0c(void* p) { return true; }

extern "C" bool fn_025527c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0255280c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02552850(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02552894(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02552a08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02552a14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02552a20(void* p) { return false; }

extern "C" bool fn_02552a28(void* p) { return false; }

extern "C" bool fn_02552a30(void* p) { return true; }

extern "C" bool fn_02552a38(void* p) { return false; }

extern "C" bool fn_02552a40(void* p) { return false; }

extern "C" bool fn_02552a48(void* p) { return true; }

extern "C" int fn_0255305c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02553064(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02553084(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255308c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8d0, data_1048b8d4, data_100dd510, Token,
                            data_10485ed8, data_10486e88, data_100dd500, Token, data_10485ed0,
                            data_10486d38, data_100dd4f0);

extern "C" bool fn_02553098(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
