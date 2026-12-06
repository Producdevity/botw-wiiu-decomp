#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_029241f0(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" bool fn_02924380(void* p) { return false; }

extern "C" bool fn_02924388(void* p) { return false; }

extern "C" bool fn_02924390(void* p) { return true; }

extern "C" bool fn_02924398(void* p) { return false; }

extern "C" bool fn_029243a0(void* p) { return false; }

extern "C" bool fn_029243a8(void* p) { return true; }

extern "C" int fn_029243c0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029243c8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029243e8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029243f0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_029243fc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02924438(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048decc, data_1048ded0, data_10166c1c, Pointer,
                            data_1048cf60, data_1048cf5c, data_10166c0c, Pointer, data_10485ed8,
                            data_10486e88, data_10166bfc, Pointer, data_10485ed0, data_10486d38,
                            data_10166bec);

extern "C" bool fn_02924474(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
