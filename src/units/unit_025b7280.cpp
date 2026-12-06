#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025b616c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025b7520(void* p) { return true; }

extern "C" bool fn_025b7528(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025b7534(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025b7540(void* p) { return false; }

extern "C" bool fn_025b7548(void* p) { return false; }

extern "C" bool fn_025b7550(void* p) { return true; }

extern "C" bool fn_025b7558(void* p) { return false; }

extern "C" bool fn_025b7560(void* p) { return true; }

extern "C" int fn_025b7578(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025b7580(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025b75a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b75a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bd20, data_1048bd24, data_100ec088, Pointer,
                            data_1048bd18, data_1048bd1c, data_100ec040, Pointer, data_10485ed8,
                            data_10486e88, data_100ec030, Pointer, data_10485ed0, data_10486d38,
                            data_100ec020);

extern "C" bool fn_025b75b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
