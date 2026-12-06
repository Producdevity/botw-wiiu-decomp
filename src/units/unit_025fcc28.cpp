#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025fd1ec(void*, const void*);

extern "C" unsigned char data_100f3c6c[];

extern "C" void* fn_025fcb54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_025fd1ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f3c6c;
    return storage;
}

extern "C" void fn_025fd268(void* object, unsigned flags);

extern "C" void fn_025fcbb8(void* object, unsigned flags) {
    teardown::destroy<fn_025fd268, 0, 0>(object, flags);
}

extern "C" bool fn_025fcc7c(void*) { return false; }

extern "C" bool fn_025fcc84(void*) { return false; }

extern "C" bool fn_025fcc8c(void* p) { return true; }

extern "C" bool fn_025fcc94(void* p) { return false; }

extern "C" bool fn_025fcc9c(void* p) { return false; }

extern "C" bool fn_025fcca4(void*) { return true; }

extern "C" void fn_025fccac(void*) {}

extern "C" int fn_025fccbc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025fccc4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025fcce4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025fccec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025fccf8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_025fcd34(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048beac, data_1048beb0, data_100f3c54, Pointer,
                            data_1048bea4, data_1048bea8, data_100f3c44, Pointer, data_10485ed8,
                            data_10486e88, data_100f3c34, Pointer, data_10485ed0, data_10486d38,
                            data_100f3c24);

extern "C" bool fn_025fcd70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
