#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0292ff58(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_10169114[];

extern "C" void* fn_0292fff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = data_10169114;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_02930064(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02919b40(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101690f4;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x24];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029300c8(void* object) {
    Registration registration;

    fn_02919b40(object);
    registration.second = &data_10263910;
    registration.first = &data_101690f4;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_029304c0(void*) { return false; }

extern "C" bool fn_029304c8(void*) { return false; }

extern "C" bool fn_029304d0(void* p) { return true; }

extern "C" bool fn_029304d8(void* p) { return false; }

extern "C" bool fn_029304e0(void* p) { return false; }

extern "C" bool fn_029304e8(void*) { return true; }

extern "C" void fn_029304f0(void*) {}

extern "C" int fn_02930500(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02930508(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02930528(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02930530(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0293053c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02930578(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048df88, data_1048df84, data_101690e4, Pointer,
                            data_1048cf60, data_1048cf5c, data_101690d4, Pointer, data_10485ed8,
                            data_10486e88, data_101690c4, Pointer, data_10485ed0, data_10486d38,
                            data_101690b4);

extern "C" bool fn_029305b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
