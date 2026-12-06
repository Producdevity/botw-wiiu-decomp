#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0265a5f8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02652f6c(void*, const void*);

extern "C" unsigned char data_101021d0[];

extern "C" void* fn_0265a698(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(192);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02652f6c(storage, a);
    *(const void**)((char*)storage + 12) = data_101021d0;
    *(unsigned*)((char*)storage + 188) = 0;
    return storage;
}

extern "C" void fn_02652fd0(void* object, unsigned flags);

extern "C" void fn_0265a704(void* object, unsigned flags) {
    teardown::destroy<fn_02652fd0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02653034(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101021a8;

namespace {
struct SubobjectOwner {
    char unknown_0[0xBC];
    char member;
};
} // namespace

extern "C" void fn_0265a9d4(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02653034(object);
    registration.second = &data_10263910;
    registration.first = &data_101021a8;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0265ac8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0265ac98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0265aca4(void*) { return false; }

extern "C" bool fn_0265acac(void*) { return false; }

extern "C" bool fn_0265acb4(void* p) { return true; }

extern "C" bool fn_0265acbc(void* p) { return false; }

extern "C" bool fn_0265acc4(void* p) { return false; }

extern "C" bool fn_0265accc(void*) { return true; }

extern "C" void fn_0265acd4(void*) {}

extern "C" int fn_0265ace4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0265acec(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0265ad0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265ad14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c258, data_1048c25c, data_10102180, Pointer,
                            data_1048c00c, data_1048c010, data_10102170, Pointer, data_1048b5e0,
                            data_1048b5e4, data_10102150, Token, data_10485ed8, data_10486e88,
                            data_10102140, Token, data_10485ed0, data_10486d38, data_10102130);

extern "C" bool fn_0265ad8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
