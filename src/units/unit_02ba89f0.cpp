#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101b5150[];

extern "C" void* fn_02ba88fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101b5150;
    return storage;
}

extern "C" unsigned data_1050e3bc;

extern "C" float data_1050e3c0;

extern "C" float data_1050e3c4;

extern "C" unsigned data_1050e3c8;

extern "C" const float data_101b5148;

extern "C" const float data_101b514c;

extern "C" void fn_02ba89f0() {
    data_1050e3bc = 0;
    data_1050e3c0 = data_101b5148;
    data_1050e3c4 = data_101b514c;
    data_1050e3c8 = 0x8004efu;
}

extern "C" bool fn_02ba8a30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba8a3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba8a48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba8a54(void*) { return false; }

extern "C" bool fn_02ba8a5c(void*) { return false; }

extern "C" bool fn_02ba8a64(void*, void*) { return true; }

extern "C" void fn_02ba8a70(void*) {}

extern "C" bool fn_02ba8a78(void* p) { return false; }

extern "C" bool fn_02ba8a80(void* p) { return false; }

extern "C" bool fn_02ba8a88(void*) { return true; }

extern "C" void fn_02ba8a90(void*) {}

extern "C" void* fn_02ba8a94(void*, void*) { return 0; }

extern "C" int fn_02ba8a9c(const void*) { return 0; }

extern "C" bool fn_02ba8aa4(void*, void*, void*) { return true; }

extern "C" void* fn_02ba8aac(const void*) { return 0; }

extern "C" bool fn_02ba8ab4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba8ac8(void*) {}

extern "C" void* fn_02ba8acc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba8ad8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc14, data_10490578, data_101b5128, Token,
                            data_10485ed4, data_10486d3c, data_101b5108, Token, data_10485ed0,
                            data_10486d38, data_101b50f8);

extern "C" bool fn_02ba8ae0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
