#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_020f3820(void* p) { return (char*)p + 188; }

typedef int s32;

extern "C" void fn_020f2b3c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1001ecdc;

extern "C" void fn_020f3a64(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_020f2b3c(object);
    pair.shared = &data_10263910;
    pair.data = &data_1001ecdc;
    fn_030e9b44(object, (char*)object + 0x6C, &pair.data);
}

extern "C" bool fn_020f3d68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f3d74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f3d80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f3d8c(void* p) { return false; }

extern "C" bool fn_020f3d94(void* p) { return false; }

extern "C" bool fn_020f3d9c(void* p) { return true; }

extern "C" bool fn_020f3da4(void* p) { return false; }

extern "C" bool fn_020f3dac(void* p) { return false; }

extern "C" bool fn_020f3db4(void* p) { return true; }

extern "C" void* fn_020f3dc0(void*, void*) { return 0; }

extern "C" int fn_020f3dc8(const void*) { return 0; }

extern "C" bool fn_020f3dd0(void* p) { return true; }

extern "C" void* fn_020f3dd8(const void*) { return 0; }

extern "C" bool fn_020f3de0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f3df4(void*) {}

extern "C" void* fn_020f3df8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f3e00(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_020f3e08, Token, data_1048777c, data_10487780,
                            data_1001eccc, Token, data_1048774c, data_10487750, data_1001ecac,
                            Pointer, data_10487744, data_10487748, data_1001ec64, Token,
                            data_10487388, data_10487384, data_1001ec54, Token, data_10487130,
                            data_10487158, data_1001ec44, Pointer, data_10485ed4, data_10486d3c,
                            data_1001ec34, Token, data_10485ed0, data_10486d38, data_1001ec24);

extern "C" bool fn_020f3e08(const void*, const RuntimeTag* other) {
    return RuntimeType_020f3e08::isDerivedFrom(other);
}
