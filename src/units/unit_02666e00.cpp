#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02665be8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026670c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026670cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026670d8(void* p) { return false; }

extern "C" bool fn_026670e0(void* p) { return false; }

extern "C" bool fn_026670e8(void* p) { return true; }

extern "C" bool fn_026670f0(void* p) { return false; }

extern "C" bool fn_026670f8(void* p) { return true; }

extern "C" int fn_02667110(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02667118(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02667138(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02667140(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c2c4, data_1048c2c8, data_101040ec, Pointer,
                            data_1048c2bc, data_1048c2c0, data_101040ac, Pointer, data_10485ed8,
                            data_10486e88, data_1010409c, Pointer, data_10485ed0, data_10486d38,
                            data_1010408c);

extern "C" bool fn_02667150(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
