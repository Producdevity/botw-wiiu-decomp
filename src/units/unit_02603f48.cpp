#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026031fc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260332c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02603380() { return 1; }

extern "C" void fn_02603e70() {}

extern "C" bool fn_026040a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026040b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026040c0(void* p) { return false; }

extern "C" bool fn_026040c8(void* p) { return false; }

extern "C" bool fn_026040d0(void* p) { return true; }

extern "C" bool fn_026040d8(void* p) { return false; }

extern "C" bool fn_026040e0(void* p) { return false; }

extern "C" bool fn_026040e8(void* p) { return true; }

extern "C" int fn_02604100(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02604108(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02604128(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02604130(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bcf0, data_1048bcf4, data_100f4988, Token,
                            data_10485ed8, data_10486e88, data_100f4978, Token, data_10485ed0,
                            data_10486d38, data_100f4968);

extern "C" bool fn_0260413c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
