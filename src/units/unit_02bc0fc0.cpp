#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101b7af8[];

extern "C" void* fn_02bc0ecc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101b7af8;
    return storage;
}

extern "C" unsigned data_1050e750;

extern "C" float data_1050e754;

extern "C" float data_1050e758;

extern "C" unsigned data_1050e75c;

extern "C" const float data_101b7af0;

extern "C" const float data_101b7af4;

extern "C" void fn_02bc0fc0() {
    data_1050e750 = 0;
    data_1050e754 = data_101b7af0;
    data_1050e758 = data_101b7af4;
    data_1050e75c = 0x8004efu;
}

extern "C" bool fn_02bc1000(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc100c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc1018(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc1024(void*) { return false; }

extern "C" bool fn_02bc102c(void*) { return false; }

extern "C" bool fn_02bc1034(void*, void*) { return true; }

extern "C" void fn_02bc1040(void*) {}

extern "C" bool fn_02bc1048(void* p) { return false; }

extern "C" bool fn_02bc1050(void* p) { return false; }

extern "C" bool fn_02bc1058(void*) { return true; }

extern "C" void fn_02bc1060(void*) {}

extern "C" void* fn_02bc1064(void*, void*) { return 0; }

extern "C" int fn_02bc106c(const void*) { return 0; }

extern "C" bool fn_02bc1074(void*, void*, void*) { return true; }

extern "C" void* fn_02bc107c(const void*) { return 0; }

extern "C" bool fn_02bc1084(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc1098(void*) {}

extern "C" void* fn_02bc109c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc10a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc4c, data_104905b0, data_101b7ac0, Token,
                            data_10485ed4, data_10486d3c, data_101b7ab0, Token, data_10485ed0,
                            data_10486d38, data_101b7aa0);

extern "C" bool fn_02bc10b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
