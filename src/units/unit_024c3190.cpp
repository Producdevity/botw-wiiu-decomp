#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024c3000(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024c303c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024c2d50(void*, const void*);

extern "C" unsigned char data_100c7ae8[];

extern "C" void* fn_024c307c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_024c2d50(storage, arg);
    *(const void**)((char*)storage + 12) = data_100c7ae8;
    return storage;
}

extern "C" void fn_024c2db4(void* object, unsigned flags);

extern "C" void fn_024c30e0(void* object, unsigned flags) {
    teardown::destroy<fn_024c2db4, 0, 0>(object, flags);
}

extern "C" float* fn_0294ecd8(int handle);

extern "C" void fn_024c3148(int* handle, float* out) {
    float* source = fn_0294ecd8(*handle);
    out[0] = source[0];
    out[1] = source[1];
    out[2] = source[2];
}

extern "C" bool fn_024c31e4(void*) { return false; }

extern "C" bool fn_024c31ec(void*) { return false; }

extern "C" bool fn_024c31f4(void* p) { return true; }

extern "C" bool fn_024c31fc(void* p) { return false; }

extern "C" bool fn_024c3204(void* p) { return false; }

extern "C" bool fn_024c320c(void*) { return true; }

extern "C" void fn_024c3214(void*) {}

extern "C" int fn_024c3224(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024c322c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024c324c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c3254(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024c3260(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024c329c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b19c, data_1048b1a0, data_100c7ad0, Pointer,
                            data_1048b194, data_1048b198, data_100c7ac0, Pointer, data_10485ed8,
                            data_10486e88, data_100c7ab0, Pointer, data_10485ed0, data_10486d38,
                            data_100c7aa0);

extern "C" bool fn_024c32d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
