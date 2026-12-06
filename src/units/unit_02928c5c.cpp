#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02928790(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_029287cc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" int data_10167c48;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02919844(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02928808(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = &data_10167c48;
    void* member = (char*)storage + 36;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

typedef int s32;

extern "C" void fn_02919b40(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10167c28;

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

extern "C" void fn_02928a50(void* object) {
    Registration registration;

    fn_02919b40(object);
    registration.second = &data_10263910;
    registration.first = &data_10167c28;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02928e84(void* p) { return false; }

extern "C" bool fn_02928e8c(void* p) { return false; }

extern "C" bool fn_02928e94(void* p) { return true; }

extern "C" bool fn_02928e9c(void* p) { return false; }

extern "C" bool fn_02928ea4(void* p) { return false; }

extern "C" bool fn_02928eac(void* p) { return true; }

extern "C" int fn_02928ec4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02928ecc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02928eec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02928ef4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02928f00(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02928f3c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048df1c, data_1048df20, data_10167bd8, Pointer,
                            data_1048cf60, data_1048cf5c, data_10167bc8, Pointer, data_10485ed8,
                            data_10486e88, data_10167bb8, Pointer, data_10485ed0, data_10486d38,
                            data_10167ba8);

extern "C" bool fn_02928f78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
