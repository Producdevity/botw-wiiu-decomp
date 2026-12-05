#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_1001c080[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020deda0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001c080;
    }
    fn_030e9b44(self, (char*)self + 28, &key);
}

extern "C" unsigned data_1049e5ac;

extern "C" float data_1049e5b0;

extern "C" float data_1049e5b4;

extern "C" unsigned data_1049e5b8;

extern "C" const float data_1001c08c;

extern "C" const float data_1001c090;

extern "C" void fn_020dede0() {
    data_1049e5ac = 0;
    data_1049e5b0 = data_1001c08c;
    data_1049e5b4 = data_1001c090;
    data_1049e5b8 = 0x8004efu;
}

extern "C" bool fn_020dee20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dee2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dee38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dee44(void* p) { return false; }

extern "C" bool fn_020dee4c(void* p) { return false; }

extern "C" bool fn_020dee54(void* p) { return true; }

extern "C" bool fn_020dee5c(void* p) { return false; }

extern "C" bool fn_020dee64(void* p) { return true; }

extern "C" void* fn_020dee70(void*, void*) { return 0; }

extern "C" int fn_020dee78(const void*) { return 0; }

extern "C" bool fn_020dee80(void* p) { return true; }

extern "C" void* fn_020dee88(const void*) { return 0; }

extern "C" bool fn_020dee90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020deea4(void*) {}

extern "C" void* fn_020deea8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020deeb0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487654, data_10487658, data_1001c070, Pointer,
                            data_10486d78, data_10486e2c, data_1001c050, Pointer, data_10485ed4,
                            data_10486d3c, data_1001c040, Pointer, data_10485ed0, data_10486d38,
                            data_1001c030);

extern "C" bool fn_020deec0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
