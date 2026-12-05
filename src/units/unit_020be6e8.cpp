#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10016458[];

extern "C" void* fn_020be4b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10016458;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020be51c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020be570(void* p) { return true; }

extern "C" unsigned data_1049d4ec;

extern "C" float data_1049d4f0;

extern "C" float data_1049d4f4;

extern "C" unsigned data_1049d4f8;

extern "C" const float data_10016450;

extern "C" const float data_10016454;

extern "C" void fn_020be6e8() {
    data_1049d4ec = 0;
    data_1049d4f0 = data_10016450;
    data_1049d4f4 = data_10016454;
    data_1049d4f8 = 0x8004efu;
}

extern "C" bool fn_020be728(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020be734(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020be740(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020be74c(void*) { return false; }

extern "C" bool fn_020be754(void*) { return false; }

extern "C" bool fn_020be75c(void* p) { return true; }

extern "C" bool fn_020be764(void* p) { return false; }

extern "C" bool fn_020be76c(void* p) { return false; }

extern "C" bool fn_020be774(void*) { return true; }

extern "C" void fn_020be77c(void*) {}

extern "C" void* fn_020be780(void*, void*) { return 0; }

extern "C" int fn_020be788(const void*) { return 0; }

extern "C" bool fn_020be790(void*, void*, void*) { return true; }

extern "C" void* fn_020be798(const void*) { return 0; }

extern "C" bool fn_020be7a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020be7b4(void*) {}

extern "C" void* fn_020be7b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020be7c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487334, data_10487338, data_10016418, Token,
                            data_10485ed4, data_10486d3c, data_10016408, Token, data_10485ed0,
                            data_10486d38, data_100163f8);

extern "C" bool fn_020be7c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
