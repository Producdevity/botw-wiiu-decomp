#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"
#include "botw/virtual_child_forwarding.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025d65cc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025d75a0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_025d75cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025d771c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025d7728(void* p) { return false; }

extern "C" bool fn_025d7730(void* p) { return false; }

extern "C" bool fn_025d7738(void* p) { return true; }

extern "C" bool fn_025d7740(void* p) { return true; }

extern "C" bool fn_025d774c(void* p) { return false; }

extern "C" bool fn_025d7754(void* p) { return false; }

extern "C" bool fn_025d775c(void* p) { return true; }

extern "C" int fn_025d7904(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025d790c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025d792c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d7934(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bde8, data_1048bde4, data_100efa68, Token,
                            data_10485ed8, data_10486e88, data_100efa58, Token, data_10485ed0,
                            data_10486d38, data_100efa48);

extern "C" bool fn_025d7940(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_025d79fc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}
