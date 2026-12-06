#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026749c0(void*, const void*);

extern "C" unsigned char data_101070cc[];

extern "C" void* fn_0267a518(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_026749c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101070cc;
    return storage;
}

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_0267a57c(void* object, unsigned flags) {
    teardown::destroy<fn_02674a24, 0, 0>(object, flags);
}

extern "C" bool fn_0267a7b4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0267aa18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267aa24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0267aa30(void*) { return false; }

extern "C" bool fn_0267aa38(void*) { return false; }

extern "C" bool fn_0267aa40(void* p) { return true; }

extern "C" bool fn_0267aa48(void* p) { return false; }

extern "C" bool fn_0267aa50(void* p) { return false; }

extern "C" bool fn_0267aa58(void*) { return true; }

extern "C" void fn_0267aa60(void*) {}

extern "C" int fn_0267aa70(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0267aa78(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0267aa98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267aaa0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c388, data_1048c38c, data_10107078, Pointer,
                            data_1048c33c, data_1048c340, data_10107068, Pointer, data_10485ed8,
                            data_10486e88, data_10107058, Pointer, data_10485ed0, data_10486d38,
                            data_10107048);

extern "C" bool fn_0267aaac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
