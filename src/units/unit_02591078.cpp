#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02590694(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0259075c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025912a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025912e4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02591458(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02591464(void* p) { return false; }

extern "C" bool fn_0259146c(void* p) { return false; }

extern "C" bool fn_02591474(void* p) { return true; }

extern "C" bool fn_0259147c(void* p) { return true; }

extern "C" bool fn_02591488(void* p) { return false; }

extern "C" bool fn_02591490(void* p) { return false; }

extern "C" bool fn_02591498(void* p) { return true; }

extern "C" int fn_0259178c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02591794(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025917b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025917bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc20, data_1048bc24, data_100e7ac0, Token,
                            data_10485ed8, data_10486e88, data_100e7ab0, Token, data_10485ed0,
                            data_10486d38, data_100e7aa0);

extern "C" bool fn_025917c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
