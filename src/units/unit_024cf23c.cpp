#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024ce560(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024ce5b4(void* p) { return true; }

extern "C" bool fn_024cf570(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024cf57c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024cf588(void* p) { return false; }

extern "C" bool fn_024cf590(void* p) { return false; }

extern "C" bool fn_024cf598(void* p) { return true; }

extern "C" bool fn_024cf5a0(void* p) { return false; }

extern "C" bool fn_024cf5a8(void* p) { return false; }

extern "C" bool fn_024cf5b0(void* p) { return true; }

extern "C" int fn_024cf5c8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024cf5d0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024cf5f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024cf5f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024cf604(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_024cf640(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_024cf648(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b290, data_1048b28c, data_100c95e8, Pointer,
                            data_1048b288, data_1048b284, data_100c95c8, Pointer, data_10485ed8,
                            data_10486e88, data_100c95b8, Pointer, data_10485ed0, data_10486d38,
                            data_100c95a8);

extern "C" bool fn_024cf680(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
