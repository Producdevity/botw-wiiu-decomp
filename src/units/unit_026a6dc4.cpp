#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026a6c8c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026a6cc8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026049a4(void*, const void*);

extern "C" unsigned char data_1010d9cc[];

extern "C" void* fn_026a6d04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_026049a4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010d9cc;
    return storage;
}

extern "C" void fn_02604a14(void* object, unsigned flags);

extern "C" void fn_026a6d68(void* object, unsigned flags) {
    teardown::destroy<fn_02604a14, 0, 0>(object, flags);
}

extern "C" bool fn_026a6e18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a6e24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a6e30(void*) { return false; }

extern "C" bool fn_026a6e38(void*) { return false; }

extern "C" bool fn_026a6e40(void* p) { return true; }

extern "C" bool fn_026a6e48(void* p) { return false; }

extern "C" bool fn_026a6e50(void* p) { return false; }

extern "C" bool fn_026a6e58(void*) { return true; }

extern "C" void fn_026a6e60(void*) {}

extern "C" int fn_026a6e70(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026a6e78(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026a6e98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a6ea0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026a6eac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c55c, data_1048c560, data_1010d9b4, Pointer,
                            data_1048bef4, data_1048bef8, data_1010d9a4, Pointer, data_10485ed8,
                            data_10486e88, data_1010d994, Pointer, data_10485ed0, data_10486d38,
                            data_1010d984);

extern "C" bool fn_026a6ee8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
