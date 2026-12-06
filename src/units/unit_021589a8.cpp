#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_031123d0(void*, const void*);

extern "C" unsigned char data_10030668[];

extern "C" void* fn_021587a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_031123d0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10030668;
    return storage;
}

extern "C" void fn_03112434(void* object, unsigned flags);

extern "C" void fn_02158804(void* object, unsigned flags) {
    teardown::destroy<fn_03112434, 0, 0>(object, flags);
}

extern "C" int fn_0339eae8(void*);

extern "C" void fn_03486cd4(void*, void*, int);

namespace {
struct LookupMemberOwner {
    char unknown_0[0x1F8];
    char member[1];
};
} // namespace

extern "C" void fn_02158858(void** holder) {
    void* object = *holder;
    int found = fn_0339eae8(object);

    if (found != 0) {
        fn_03486cd4(reinterpret_cast<void*>(found), static_cast<LookupMemberOwner*>(object)->member,
                    1);
    }
}

extern "C" bool fn_02158bd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02158bdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02158be8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02158bf4(void*) { return false; }

extern "C" bool fn_02158bfc(void*) { return false; }

extern "C" void fn_02158c08(void*) {}

extern "C" bool fn_02158c0c(void* p) { return false; }

extern "C" bool fn_02158c14(void* p) { return false; }

extern "C" bool fn_02158c1c(void*) { return true; }

extern "C" void fn_02158c24(void*) {}

extern "C" void* fn_02158c28(void*, void*) { return 0; }

extern "C" int fn_02158c30(const void*) { return 0; }

extern "C" bool fn_02158c38(void*, void*, void*) { return true; }

extern "C" void* fn_02158c40(const void*) { return 0; }

extern "C" bool fn_02158c48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02158c5c(void*) {}

extern "C" void* fn_02158c60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02158c6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487e48, data_10487e4c, data_10030614, Pointer,
                            data_10487e38, data_10487e3c, data_10030604, Pointer, data_10485ed4,
                            data_10486d3c, data_100305f4, Pointer, data_10485ed0, data_10486d38,
                            data_100305e4);

extern "C" bool fn_02158c74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
