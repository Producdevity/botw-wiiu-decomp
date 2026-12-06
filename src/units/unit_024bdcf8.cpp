#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024bdb0c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024bdb48(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_024bdefc(void* storage, const void* source);

extern "C" void* fn_0312534c(void*);

extern "C" const unsigned char data_100c6ab8;

namespace {
struct VtableSubobjectOwner {
    char unknown_0[0xC];
    const void* vtable;
    char unknown_10[0x74];
    char member_84[1];
};
} // namespace

extern "C" void* fn_024bdb84(void* storage, const void* source) {
    if (storage == 0) {
        storage = fn_0308e578(0xF4);
        if (storage == 0) {
            return storage;
        }
    }
    fn_024bdefc(storage, source);
    static_cast<VtableSubobjectOwner*>(storage)->vtable = &data_100c6ab8;
    fn_0312534c(static_cast<VtableSubobjectOwner*>(storage)->member_84);
    return storage;
}

extern "C" bool fn_024bdd4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024bdd58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024bdd64(void* p) { return false; }

extern "C" bool fn_024bdd6c(void* p) { return true; }

extern "C" bool fn_024bdd74(void* p) { return false; }

extern "C" bool fn_024bdd7c(void* p) { return false; }

extern "C" int fn_024bdd94(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024bdd9c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024bddbc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024bddc4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024bddd8(void* p) { return true; }

extern "C" bool fn_024bdde0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b15c, data_1048b160, data_100c6aa0, Pointer,
                            data_1048b154, data_1048b158, data_100c6a90, Pointer, data_10485ed8,
                            data_10486e88, data_100c6a80, Pointer, data_10485ed0, data_10486d38,
                            data_100c6a70);

extern "C" bool fn_024bdde8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
