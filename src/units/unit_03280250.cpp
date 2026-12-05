#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0327fd44(void* p) { *(int*)((char*)p + 28) = 0; }

extern "C" unsigned data_1054cad0;

extern "C" float data_1054cad4;

extern "C" float data_1054cad8;

extern "C" unsigned data_1054cadc;

extern "C" const float data_1029ee70;

extern "C" const float data_1029ee74;

extern "C" void fn_03280250() {
    data_1054cad0 = 0;
    data_1054cad4 = data_1029ee70;
    data_1054cad8 = data_1029ee74;
    data_1054cadc = 0x8004efu;
}

extern "C" void* fn_03280290(void* p) { return (char*)p + 44; }

extern "C" bool fn_03280298(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032802a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032802b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032802bc(void* p) { return false; }

extern "C" bool fn_032802c4(void* p) { return false; }

extern "C" bool fn_032802cc(void* p) { return true; }

extern "C" bool fn_032802d8(void* p) { return false; }

extern "C" bool fn_032802e0(void* p) { return true; }

extern "C" void* fn_032802ec(void*, void*) { return 0; }

extern "C" int fn_032802f4(const void*) { return 0; }

extern "C" bool fn_032802fc(void* p) { return true; }

extern "C" void* fn_03280304(const void*) { return 0; }

extern "C" bool fn_0328030c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03280320(void*) {}

extern "C" void* fn_03280324(const void*, unsigned int) { return 0; }

extern "C" bool fn_0328032c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487614, data_10487618, data_1029ee14, Pointer,
                            data_10486d78, data_10486e2c, data_1029ee04, Pointer, data_10485ed4,
                            data_10486d3c, data_1029edf4, Pointer, data_10485ed0, data_10486d38,
                            data_1029ede4);

extern "C" bool fn_03280334(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
