#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_10167170[];

extern "C" void* fn_02925890(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02919844(storage, arg);
    *(const void**)((char*)storage + 12) = data_10167170;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_029258f4(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" bool fn_02925d90(void*) { return false; }

extern "C" bool fn_02925d98(void*) { return false; }

extern "C" bool fn_02925da0(void* p) { return true; }

extern "C" bool fn_02925da8(void* p) { return false; }

extern "C" bool fn_02925db0(void* p) { return false; }

extern "C" bool fn_02925db8(void*) { return true; }

extern "C" void fn_02925dc0(void*) {}

extern "C" int fn_02925dd0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02925dd8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02925df8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02925e00(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02925e0c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02925e48(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dee4, data_1048dee8, data_1016710c, Pointer,
                            data_1048cf60, data_1048cf5c, data_101670fc, Pointer, data_10485ed8,
                            data_10486e88, data_101670ec, Pointer, data_10485ed0, data_10486d38,
                            data_101670dc);

extern "C" bool fn_02925e84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
