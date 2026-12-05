#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03280434(void* p) { return false; }

extern "C" void fn_032804fc(void* p) { *(int*)((char*)p + 52) = 0; }

extern "C" unsigned data_1054cae0;

extern "C" float data_1054cae4;

extern "C" float data_1054cae8;

extern "C" unsigned data_1054caec;

extern "C" const float data_1029f070;

extern "C" const float data_1029f074;

extern "C" void fn_032808f0() {
    data_1054cae0 = 0;
    data_1054cae4 = data_1029f070;
    data_1054cae8 = data_1029f074;
    data_1054caec = 0x8004efu;
}

extern "C" void* fn_03280930(void* p) { return (char*)p + 28; }

extern "C" bool fn_03280938(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03280944(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03280950(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0328095c(void* p) { return false; }

extern "C" bool fn_03280964(void* p) { return false; }

extern "C" bool fn_0328096c(void* p) { return true; }

extern "C" bool fn_0328097c(void* p) { return false; }

extern "C" bool fn_03280984(void* p) { return true; }

extern "C" void* fn_03280990(void*, void*) { return 0; }

extern "C" int fn_03280998(const void*) { return 0; }

extern "C" bool fn_032809a0(void* p) { return true; }

extern "C" void* fn_032809a8(const void*) { return 0; }

extern "C" bool fn_032809b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032809c4(void*) {}

extern "C" void* fn_032809c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032809d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbcc, data_1049297c, data_1029f060, Pointer,
                            data_10486d78, data_10486e2c, data_1029f050, Pointer, data_10485ed4,
                            data_10486d3c, data_1029f040, Pointer, data_10485ed0, data_10486d38,
                            data_1029f030);

extern "C" bool fn_032809d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
