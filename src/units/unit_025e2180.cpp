#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025e1298(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025e12d4(void* p) { return false; }

extern "C" bool fn_025e12dc(void* p) { return true; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025e1404(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025e23a8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025e251c(void* p) { return false; }

extern "C" bool fn_025e2524(void* p) { return false; }

extern "C" bool fn_025e252c(void* p) { return true; }

extern "C" bool fn_025e2534(void* p) { return true; }

extern "C" bool fn_025e253c(void* p) { return false; }

extern "C" bool fn_025e2544(void* p) { return false; }

extern "C" bool fn_025e254c(void* p) { return true; }

extern "C" int fn_025e26b0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025e26b8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025e26d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025e26e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be00, data_1048bdfc, data_100f0938, Token,
                            data_10485ed8, data_10486e88, data_100f0928, Token, data_10485ed0,
                            data_10486d38, data_100f0918);

extern "C" bool fn_025e26ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
