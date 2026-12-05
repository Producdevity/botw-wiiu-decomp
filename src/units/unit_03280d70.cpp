#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037a2038(int);

extern "C" int fn_03280b9c(int* slot) {
    int handle = *slot;

    if (handle == 0) {
        return 1;
    }
    fn_037a2038(handle);
    return 0;
}

extern "C" unsigned data_1054caf0;

extern "C" float data_1054caf4;

extern "C" float data_1054caf8;

extern "C" unsigned data_1054cafc;

extern "C" const float data_1029f260;

extern "C" const float data_1029f264;

extern "C" void fn_03280d70() {
    data_1054caf0 = 0;
    data_1054caf4 = data_1029f260;
    data_1054caf8 = data_1029f264;
    data_1054cafc = 0x8004efu;
}

extern "C" void* fn_03280db0(void* p) { return (char*)p + 28; }

extern "C" bool fn_03280db8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03280dc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03280dd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03280ddc(void* p) { return false; }

extern "C" bool fn_03280de4(void* p) { return false; }

extern "C" bool fn_03280dec(void* p) { return true; }

extern "C" bool fn_03280dfc(void* p) { return false; }

extern "C" bool fn_03280e04(void* p) { return true; }

extern "C" void* fn_03280e10(void*, void*) { return 0; }

extern "C" int fn_03280e18(const void*) { return 0; }

extern "C" bool fn_03280e20(void* p) { return true; }

extern "C" void* fn_03280e28(const void*) { return 0; }

extern "C" bool fn_03280e30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03280e44(void*) {}

extern "C" void* fn_03280e48(const void*, unsigned int) { return 0; }

extern "C" bool fn_03280e50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbd0, data_10492980, data_1029f250, Pointer,
                            data_10486d78, data_10486e2c, data_1029f240, Pointer, data_10485ed4,
                            data_10486d3c, data_1029f230, Pointer, data_10485ed0, data_10486d38,
                            data_1029f220);

extern "C" bool fn_03280e60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
