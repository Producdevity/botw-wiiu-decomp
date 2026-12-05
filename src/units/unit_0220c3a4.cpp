#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022091d8(void*, const void*);

extern "C" unsigned char data_10053f08[];

extern "C" void* fn_0220c1c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_022091d8(storage, arg);
    *(const void**)((char*)storage + 12) = data_10053f08;
    return storage;
}

extern "C" void fn_0220926c(void* object, unsigned flags);

extern "C" void fn_0220c228(void* object, unsigned flags) {
    teardown::destroy<fn_0220926c, 0, 0>(object, flags);
}

extern "C" unsigned data_104ac8e0;

extern "C" float data_104ac8e4;

extern "C" float data_104ac8e8;

extern "C" unsigned data_104ac8ec;

extern "C" const float data_10053f00;

extern "C" const float data_10053f04;

extern "C" void fn_0220c3a4() {
    data_104ac8e0 = 0;
    data_104ac8e4 = data_10053f00;
    data_104ac8e8 = data_10053f04;
    data_104ac8ec = 0x8004efu;
}

extern "C" bool fn_0220c3e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220c3f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220c3fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220c408(void*) { return false; }

extern "C" bool fn_0220c410(void*) { return false; }

extern "C" bool fn_0220c418(void* p) { return true; }

extern "C" bool fn_0220c420(void* p) { return false; }

extern "C" bool fn_0220c428(void* p) { return false; }

extern "C" bool fn_0220c430(void*) { return true; }

extern "C" void fn_0220c438(void*) {}

extern "C" void* fn_0220c43c(void*, void*) { return 0; }

extern "C" int fn_0220c444(const void*) { return 0; }

extern "C" bool fn_0220c44c(void*, void*, void*) { return true; }

extern "C" void* fn_0220c454(const void*) { return 0; }

extern "C" bool fn_0220c45c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220c470(void*) {}

extern "C" void* fn_0220c474(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220c47c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488b50, data_10488b54, data_10053ee0, Pointer,
                            data_10488b30, data_10488b34, data_10053ed0, Pointer, data_10487c80,
                            data_10487c84, data_10053eb0, Token, data_10485ed4, data_10486d3c,
                            data_10053ea0, Token, data_10485ed0, data_10486d38, data_10053e90);

extern "C" bool fn_0220c484(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
