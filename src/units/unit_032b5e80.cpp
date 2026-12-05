#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b57f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_032b5844(void* object) {
    int zero = 0;
    *((unsigned char*)object + 16) = zero;
    *((unsigned char*)object + 17) = zero;
    int offset = 18;
    *(unsigned short*)((char*)object + offset) = 0;
}

extern "C" bool fn_032b5e74(void* p) { return true; }

extern "C" unsigned data_1054d018;

extern "C" float data_1054d01c;

extern "C" float data_1054d020;

extern "C" unsigned data_1054d024;

extern "C" const float data_102a591c;

extern "C" const float data_102a5920;

extern "C" void fn_032b5e80() {
    data_1054d018 = 0;
    data_1054d01c = data_102a591c;
    data_1054d020 = data_102a5920;
    data_1054d024 = 0x8004efu;
}

extern "C" bool fn_032b5ec0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b5ecc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b5ed8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b5ee4(void* p) { return false; }

extern "C" bool fn_032b5eec(void* p) { return false; }

extern "C" bool fn_032b5ef4(void* p) { return true; }

extern "C" bool fn_032b5f00(void* p) { return false; }

extern "C" bool fn_032b5f08(void* p) { return false; }

extern "C" bool fn_032b5f10(void* p) { return true; }

extern "C" void* fn_032b5f1c(void*, void*) { return 0; }

extern "C" int fn_032b5f24(const void*) { return 0; }

extern "C" bool fn_032b5f2c(void* p) { return true; }

extern "C" void* fn_032b5f34(const void*) { return 0; }

extern "C" bool fn_032b5f3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b5f50(void*) {}

extern "C" void* fn_032b5f54(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b5f5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd88, data_10492c90, data_102a58f0, Token,
                            data_10485ed4, data_10486d3c, data_102a58e0, Token, data_10485ed0,
                            data_10486d38, data_102a58d0);

extern "C" bool fn_032b5f64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
