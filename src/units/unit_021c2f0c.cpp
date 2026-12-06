#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10043704[];

extern "C" void* fn_021c2c84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10043704;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c2cf0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c2d44(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_03679688(void*, void*, int, void*, void*);

extern "C" void* data_1047be88;

namespace {
struct ValuePointerOwner {
    char unknown_0[0x10];
    void** value_10;
};
} // namespace

extern "C" void fn_021c2d50(void* object) {
    fn_03679688(data_1047be88, *static_cast<ValuePointerOwner*>(object)->value_10, 1, 0, 0);
    fn_030ea2cc(object);
}

extern "C" void fn_021c2da0(void*) {}

extern "C" unsigned data_104a9884;

extern "C" float data_104a9888;

extern "C" float data_104a988c;

extern "C" unsigned data_104a9890;

extern "C" const float data_100436fc;

extern "C" const float data_10043700;

extern "C" void fn_021c2f0c() {
    data_104a9884 = 0;
    data_104a9888 = data_100436fc;
    data_104a988c = data_10043700;
    data_104a9890 = 0x8004efu;
}

extern "C" bool fn_021c2f4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c2f90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c2f9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c2fa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c2fb4(void*) { return false; }

extern "C" bool fn_021c2fbc(void*) { return false; }

extern "C" bool fn_021c2fc4(void* p) { return true; }

extern "C" bool fn_021c2fcc(void* p) { return false; }

extern "C" bool fn_021c2fd4(void* p) { return false; }

extern "C" bool fn_021c2fdc(void*) { return true; }

extern "C" void fn_021c2fe4(void*) {}

extern "C" void* fn_021c2fe8(void*, void*) { return 0; }

extern "C" int fn_021c2ff0(const void*) { return 0; }

extern "C" bool fn_021c2ff8(void*, void*, void*) { return true; }

extern "C" void* fn_021c3000(const void*) { return 0; }

extern "C" bool fn_021c3008(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c301c(void*) {}

extern "C" void* fn_021c3020(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c31b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488580, data_10488584, data_100436e0, Token,
                            data_10485ed4, data_10486d3c, data_100436d0, Token, data_10485ed0,
                            data_10486d38, data_100436c0);

extern "C" bool fn_021c31c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
