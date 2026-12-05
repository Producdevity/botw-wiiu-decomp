#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0233aabc(void*, const void*);

extern "C" unsigned char data_10088a14[];

extern "C" void* fn_0233c490(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0233aabc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10088a14;
    return storage;
}

extern "C" void fn_0233ab60(void* object, unsigned flags);

extern "C" void fn_0233c4f4(void* object, unsigned flags) {
    teardown::destroy<fn_0233ab60, 0, 0>(object, flags);
}

extern "C" void fn_0233ad30(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" bool fn_0370e3bc(void*, int, int);

namespace {
struct Owner {
    unsigned char padding_0[0x394];
    void* component;
};
} // namespace

extern "C" void fn_0233c548(void** object) {
    fn_0233ad30(object);
    if (fn_0370e3bc(static_cast<Owner*>(*object)->component, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned data_104b9960;

extern "C" float data_104b9964;

extern "C" float data_104b9968;

extern "C" unsigned data_104b996c;

extern "C" const float data_10088a0c;

extern "C" const float data_10088a10;

extern "C" void fn_0233c598() {
    data_104b9960 = 0;
    data_104b9964 = data_10088a0c;
    data_104b9968 = data_10088a10;
    data_104b996c = 0x8004efu;
}

extern "C" bool fn_0233c5d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233c5e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233c5f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233c5fc(void*) { return false; }

extern "C" bool fn_0233c604(void*) { return false; }

extern "C" bool fn_0233c60c(void* p) { return true; }

extern "C" bool fn_0233c614(void* p) { return false; }

extern "C" bool fn_0233c61c(void* p) { return false; }

extern "C" bool fn_0233c624(void*) { return true; }

extern "C" void fn_0233c62c(void*) {}

extern "C" void* fn_0233c630(void*, void*) { return 0; }

extern "C" int fn_0233c638(const void*) { return 0; }

extern "C" bool fn_0233c640(void*, void*, void*) { return true; }

extern "C" void* fn_0233c648(const void*) { return 0; }

extern "C" bool fn_0233c650(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233c664(void*) {}

extern "C" void* fn_0233c668(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233c670(void*, const void*) { return true; }

extern "C" void* fn_0233c678(void* p) { return (char*)p + 20; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489eec, data_10489ef0, data_100889fc, Pointer,
                            data_10489ecc, data_10489ed0, data_100889ec, Pointer, data_10485ed4,
                            data_10486d3c, data_100889dc, Pointer, data_10485ed0, data_10486d38,
                            data_100889cc);

extern "C" bool fn_0233c680(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
