#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025ba588(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_025ba678(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025ba6cc(void* p) { return true; }

extern "C" void fn_0294f4f4(int);

extern "C" void fn_025ba6f4(void* object) { fn_0294f4f4(*(int*)object); }

extern "C" bool fn_025bae04(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025bae48(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025bafbc(void* p) { return false; }

extern "C" bool fn_025bafc4(void* p) { return false; }

extern "C" bool fn_025bafcc(void* p) { return true; }

extern "C" bool fn_025bafd4(void* p) { return false; }

extern "C" bool fn_025bafdc(void* p) { return false; }

extern "C" bool fn_025bafe4(void* p) { return true; }

extern "C" int fn_025bb2d8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025bb2e0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025bb300(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025bb308(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd44, data_1048bd48, data_100ec918, Token,
                            data_10485ed8, data_10486e88, data_100ec908, Token, data_10485ed0,
                            data_10486d38, data_100ec8f8);

extern "C" bool fn_025bb314(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
