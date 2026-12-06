#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02344874(void*, const void*);

extern "C" unsigned char data_100bc504[];

extern "C" void* fn_02462b30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02344874(storage, a);
    *(const void**)((char*)storage + 12) = data_100bc504;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02462b9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02462bf8(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_02344994(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100bc4f0;

namespace {
struct SubobjectOwner {
    char unknown_0[0x24];
    char member;
};
} // namespace

extern "C" void fn_02462c84(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02344994(object);
    registration.second = &data_10263910;
    registration.first = &data_100bc4f0;
    fn_030e9b44(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02462d2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02462d38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02462d44(void*) { return false; }

extern "C" bool fn_02462d4c(void*) { return false; }

extern "C" bool fn_02462d54(void* p) { return true; }

extern "C" bool fn_02462d5c(void* p) { return false; }

extern "C" bool fn_02462d64(void* p) { return false; }

extern "C" bool fn_02462d6c(void*) { return true; }

extern "C" void fn_02462d74(void*) {}

extern "C" void* fn_02462d78(void*, void*) { return 0; }

extern "C" int fn_02462d80(const void*) { return 0; }

extern "C" bool fn_02462d88(void*, void*, void*) { return true; }

extern "C" void* fn_02462d90(const void*) { return 0; }

extern "C" bool fn_02462d98(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02462dac(void*) {}

extern "C" void* fn_02462db0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02462db8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02462e10, Token, data_1048afe0, data_1048afe4,
                            data_100bc4e0, Token, data_104877bc, data_104877c0, data_100bc4d0,
                            Pointer, data_1048739c, data_104873a0, data_100bc4c0, Token,
                            data_10487388, data_10487384, data_100bc4b0, Token, data_10487130,
                            data_10487158, data_100bc4a0, Pointer, data_10485ed4, data_10486d3c,
                            data_100bc490, Token, data_10485ed0, data_10486d38, data_100bc480);

extern "C" bool fn_02462e10(const void*, const RuntimeTag* other) {
    return RuntimeType_02462e10::isDerivedFrom(other);
}
