#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10168420[];

extern "C" void* fn_0292a998(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10168420;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0292aa08(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0292aa5c(void*, void*) { return true; }

extern "C" void fn_0292af0c(void*) {}

extern "C" bool fn_0292b094(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0292b188(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0292b1cc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0292b340(void*) { return false; }

extern "C" bool fn_0292b348(void*) { return false; }

extern "C" bool fn_0292b350(void* p) { return true; }

extern "C" bool fn_0292b358(void* p) { return false; }

extern "C" bool fn_0292b360(void* p) { return false; }

extern "C" bool fn_0292b368(void*) { return true; }

extern "C" void fn_0292b370(void*) {}

extern "C" int fn_0292b65c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0292b664(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0292b684(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292b68c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048df44, data_1048df48, data_101683a8, Token,
                            data_10485ed8, data_10486e88, data_10168398, Token, data_10485ed0,
                            data_10486d38, data_10168388);

extern "C" bool fn_0292b698(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
