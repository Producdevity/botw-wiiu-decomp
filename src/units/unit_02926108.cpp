#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_10167324[];

extern "C" void* fn_02925f80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02919844(storage, arg);
    *(const void**)((char*)storage + 12) = data_10167324;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_02925fe4(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" bool fn_02926330(void*) { return false; }

extern "C" bool fn_02926338(void*) { return false; }

extern "C" bool fn_02926340(void* p) { return true; }

extern "C" bool fn_02926348(void* p) { return false; }

extern "C" bool fn_02926350(void* p) { return false; }

extern "C" bool fn_02926358(void*) { return true; }

extern "C" void fn_02926360(void*) {}

extern "C" int fn_02926370(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02926378(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02926398(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029263a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_029263ac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_029263e8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048deec, data_1048def0, data_101672c0, Pointer,
                            data_1048cf60, data_1048cf5c, data_101672b0, Pointer, data_10485ed8,
                            data_10486e88, data_101672a0, Pointer, data_10485ed0, data_10486d38,
                            data_10167290);

extern "C" bool fn_02926424(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
