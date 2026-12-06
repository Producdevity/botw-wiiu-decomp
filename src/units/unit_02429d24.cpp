#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100b22b8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_024284ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02429a1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_024284ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_100b22b8;
    void* member = (char*)storage + 68;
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

extern "C" void fn_0242859c(void* object, unsigned flags);

extern "C" void fn_02429ab0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0242859c, 0, 0>(object, release_flags);
}

extern "C" bool fn_02429b04(void* p) { return true; }

typedef int s32;

extern "C" void fn_02429000(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100b2294;

namespace {
struct SubobjectOwner {
    char unknown_0[0x44];
    char member;
};
} // namespace

extern "C" void fn_02429b18(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02429000(object);
    registration.second = &data_10263910;
    registration.first = &data_100b2294;
    fn_030e9aa8(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02429f4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02429f58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02429f64(void* p) { return false; }

extern "C" bool fn_02429f6c(void* p) { return false; }

extern "C" bool fn_02429f74(void* p) { return true; }

extern "C" bool fn_02429f7c(void* p) { return false; }

extern "C" bool fn_02429f84(void* p) { return false; }

extern "C" bool fn_02429f8c(void* p) { return true; }

extern "C" void* fn_02429f98(void*, void*) { return 0; }

extern "C" int fn_02429fa0(const void*) { return 0; }

extern "C" bool fn_02429fa8(void* p) { return true; }

extern "C" void* fn_02429fb0(const void*) { return 0; }

extern "C" bool fn_02429fb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02429fcc(void*) {}

extern "C" void* fn_02429fd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02429fd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0242a030, Token, data_1048ac7c, data_1048ac80,
                            data_100b2254, Token, data_1048ac78, data_1048ac74, data_100b2244,
                            Pointer, data_1048739c, data_104873a0, data_100b2234, Token,
                            data_10487388, data_10487384, data_100b2224, Token, data_10487130,
                            data_10487158, data_100b2214, Pointer, data_10485ed4, data_10486d3c,
                            data_100b2204, Token, data_10485ed0, data_10486d38, data_100b21f4);

extern "C" bool fn_0242a030(const void*, const RuntimeTag* other) {
    return RuntimeType_0242a030::isDerivedFrom(other);
}
