#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025ba5dc(void*, const void*);

extern "C" unsigned char data_1014d1ac[];

extern "C" void* fn_0288368c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025ba5dc(storage, a);
    *(const void**)((char*)storage + 12) = data_1014d1ac;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned char*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_025ba678(void* object, unsigned flags);

extern "C" void fn_028836fc(void* object, unsigned flags) {
    teardown::destroy<fn_025ba678, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_025baa68(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1014d180;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x34];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02883840(void* object) {
    Registration registration;

    fn_025baa68(object);
    registration.second = &data_10263910;
    registration.first = &data_1014d180;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02883c04(void*) { return false; }

extern "C" bool fn_02883c0c(void*) { return false; }

extern "C" bool fn_02883c14(void* p) { return true; }

extern "C" bool fn_02883c1c(void* p) { return false; }

extern "C" bool fn_02883c24(void* p) { return false; }

extern "C" bool fn_02883c2c(void*) { return true; }

extern "C" void fn_02883c34(void*) {}

extern "C" int fn_02883c44(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02883c4c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02883c6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02883c74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02883c80(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d848, data_1048d84c, data_1014d118, Pointer,
                            data_1048bd44, data_1048bd48, data_1014d108, Pointer, data_10485ed8,
                            data_10486e88, data_1014d0f8, Pointer, data_10485ed0, data_10486d38,
                            data_1014d0e8);

extern "C" bool fn_02883d84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
