#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0289d3e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_0289d434() { return 1; }

extern "C" bool fn_0289df70(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0289e0e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0289e0f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0289e0fc(void* p) { return false; }

extern "C" bool fn_0289e104(void* p) { return false; }

extern "C" bool fn_0289e10c(void* p) { return true; }

extern "C" bool fn_0289e114(void* p) { return false; }

extern "C" bool fn_0289e11c(void* p) { return false; }

extern "C" bool fn_0289e124(void* p) { return true; }

extern "C" int fn_0289e288(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0289e290(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0289e2b0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289e2b8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0289e2c4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0289e300(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_0289e308(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c65c, data_1048c660, data_10152468, Pointer,
                            data_1048b288, data_1048b284, data_10152448, Pointer, data_10485ed8,
                            data_10486e88, data_10152438, Pointer, data_10485ed0, data_10486d38,
                            data_10152428);

extern "C" bool fn_0289e340(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
