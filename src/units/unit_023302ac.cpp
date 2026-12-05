#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10086ecc;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0232bfe8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0232ff54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(264);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0232bfe8(storage, a);
    *(const void**)((char*)storage + 12) = &data_10086ecc;
    void* member = (char*)storage + 256;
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

extern "C" void fn_0232c30c(void* object, unsigned flags);

extern "C" void fn_0232ffe8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0232c30c, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104b9620;

extern "C" float data_104b9624;

extern "C" float data_104b9628;

extern "C" unsigned data_104b962c;

extern "C" const float data_10086ec4;

extern "C" const float data_10086ec8;

extern "C" void fn_023302ac() {
    data_104b9620 = 0;
    data_104b9624 = data_10086ec4;
    data_104b9628 = data_10086ec8;
    data_104b962c = 0x8004efu;
}

extern "C" bool fn_023302ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023302f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02330304(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02330310(void* p) { return false; }

extern "C" bool fn_02330318(void* p) { return false; }

extern "C" bool fn_02330320(void* p) { return true; }

extern "C" bool fn_02330328(void* p) { return false; }

extern "C" bool fn_02330330(void* p) { return false; }

extern "C" bool fn_02330338(void* p) { return true; }

extern "C" void* fn_02330344(void*, void*) { return 0; }

extern "C" int fn_0233034c(const void*) { return 0; }

extern "C" bool fn_02330354(void* p) { return true; }

extern "C" void* fn_0233035c(const void*) { return 0; }

extern "C" bool fn_02330364(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02330378(void*) {}

extern "C" void* fn_0233037c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02330534(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489e94, data_10489e98, data_10086ea0, Pointer,
                            data_10489e44, data_10489e40, data_10086e90, Pointer, data_104881d4,
                            data_104881d0, data_10086e80, Token, data_10485ed4, data_10486d3c,
                            data_10086e70, Token, data_10485ed0, data_10486d38, data_10086e60);

extern "C" bool fn_0233053c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
