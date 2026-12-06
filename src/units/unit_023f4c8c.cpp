#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100a890c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023f48cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a890c;
    void* member = (char*)storage + 24;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f4960(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023f49b4(void* p) { return true; }

typedef int s32;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100a88fc;

namespace {
struct SubobjectOwner {
    char unknown_0[0x18];
    char member;
};
} // namespace

extern "C" void fn_023f4c38(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_023fea2c(object);
    registration.second = &data_10263910;
    registration.first = &data_100a88fc;
    fn_030e9aa8(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" unsigned data_104c41a8;

extern "C" float data_104c41ac;

extern "C" float data_104c41b0;

extern "C" unsigned data_104c41b4;

extern "C" const float data_100a8904;

extern "C" const float data_100a8908;

extern "C" void fn_023f4c8c() {
    data_104c41a8 = 0;
    data_104c41ac = data_100a8904;
    data_104c41b0 = data_100a8908;
    data_104c41b4 = 0x8004efu;
}

extern "C" bool fn_023f4ccc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f4cd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f4ce4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f4cf0(void* p) { return false; }

extern "C" bool fn_023f4cf8(void* p) { return false; }

extern "C" bool fn_023f4d00(void* p) { return true; }

extern "C" bool fn_023f4d08(void* p) { return false; }

extern "C" bool fn_023f4d10(void* p) { return false; }

extern "C" bool fn_023f4d18(void* p) { return true; }

extern "C" void* fn_023f4d24(void*, void*) { return 0; }

extern "C" int fn_023f4d2c(const void*) { return 0; }

extern "C" bool fn_023f4d34(void* p) { return true; }

extern "C" void* fn_023f4d3c(const void*) { return 0; }

extern "C" bool fn_023f4d44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f4d58(void*) {}

extern "C" void* fn_023f4d5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f4d64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a920, data_1048a924, data_100a88c8, Pointer,
                            data_10487388, data_10487384, data_100a88b8, Pointer, data_10487130,
                            data_10487158, data_100a88a8, Token, data_10485ed4, data_10486d3c,
                            data_100a8898, Token, data_10485ed0, data_10486d38, data_100a8888);

extern "C" bool fn_023f4d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
