#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003ec2c[];

extern "C" void* fn_021a8550(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003ec2c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a85bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021a8610(void*, void*) { return true; }

typedef unsigned char u8;

extern "C" int fn_03076fec(void*);

extern "C" void fn_030ea2cc(void*);

namespace {
struct ByteFlagsOwner {
    char unknown_0[0xB];
    u8 flags;
};
} // namespace

extern "C" void fn_021a8624(void* object) {
    if (fn_03076fec(object) != 0) {
        fn_030ea2cc(object);
        static_cast<ByteFlagsOwner*>(object)->flags |= 4;
    }
}

extern "C" void fn_021a866c(void*) {}

extern "C" bool fn_021a89ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a8a30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a8a3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a8a48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a8a54(void*) { return false; }

extern "C" bool fn_021a8a5c(void*) { return false; }

extern "C" bool fn_021a8a64(void* p) { return true; }

extern "C" bool fn_021a8a6c(void* p) { return false; }

extern "C" bool fn_021a8a74(void* p) { return false; }

extern "C" bool fn_021a8a7c(void*) { return true; }

extern "C" void fn_021a8a84(void*) {}

extern "C" void* fn_021a8a88(void*, void*) { return 0; }

extern "C" int fn_021a8a90(const void*) { return 0; }

extern "C" bool fn_021a8a98(void*, void*, void*) { return true; }

extern "C" void* fn_021a8aa0(const void*) { return 0; }

extern "C" bool fn_021a8aa8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a8abc(void*) {}

extern "C" void* fn_021a8ac0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a8c58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883cc, data_104883d0, data_1003ebfc, Token,
                            data_10485ed4, data_10486d3c, data_1003ebec, Token, data_10485ed0,
                            data_10486d38, data_1003ebdc);

extern "C" bool fn_021a8c60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
