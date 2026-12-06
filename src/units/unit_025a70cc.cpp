#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025a4fb0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025a5004(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025a7120(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025a7270(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025a727c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025a7288(void* p) { return false; }

extern "C" bool fn_025a7290(void* p) { return false; }

extern "C" bool fn_025a7298(void* p) { return true; }

extern "C" bool fn_025a72a0(void* p) { return false; }

extern "C" bool fn_025a72a8(void* p) { return false; }

extern "C" bool fn_025a72b0(void* p) { return true; }

extern "C" int fn_025a7458(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025a7460(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025a7480(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025a7488(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bca4, data_1048bca0, data_100ea214, Token,
                            data_10485ed8, data_10486e88, data_100ea204, Token, data_10485ed0,
                            data_10486d38, data_100ea1f4);

extern "C" bool fn_025a7494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
