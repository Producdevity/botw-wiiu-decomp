#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_02398728(void* p) { return *((unsigned char*)p + 153); }

extern "C" bool fn_02398978(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02398984(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02398990(void* p) { return false; }

extern "C" bool fn_02398998(void* p) { return false; }

extern "C" bool fn_023989a0(void* p) { return true; }

extern "C" bool fn_023989a8(void* p) { return false; }

extern "C" bool fn_023989b0(void* p) { return true; }

extern "C" void* fn_023989bc(void*, void*) { return 0; }

extern "C" int fn_023989c4(const void*) { return 0; }

extern "C" bool fn_023989cc(void* p) { return true; }

extern "C" void* fn_023989d4(const void*) { return 0; }

extern "C" bool fn_023989dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023989f0(void*) {}

extern "C" void* fn_023989f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023989fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a3f0, data_1048a3ec, data_10098334, Pointer,
                            data_1048a3e8, data_1048a3e4, data_100982c4, Pointer, data_10489c30,
                            data_10489c34, data_100982b4, Token, data_10485ed4, data_10486d3c,
                            data_100982a4, Token, data_10485ed0, data_10486d38, data_10098294);

extern "C" bool fn_02398a08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
