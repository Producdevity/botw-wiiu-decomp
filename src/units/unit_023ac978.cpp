#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" unsigned char data_1009d118[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023ac800(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009d118;
    }
    fn_030e9ff4(self, (char*)self + 28, &key);
}

extern "C" void* fn_023ac9ec(void* p) { return (char*)p + 32; }

extern "C" bool fn_023ac9f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023aca00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023aca0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023aca18(void* p) { return false; }

extern "C" bool fn_023aca20(void* p) { return false; }

extern "C" bool fn_023aca28(void* p) { return true; }

extern "C" bool fn_023aca30(void* p) { return true; }

extern "C" void* fn_023aca3c(void*, void*) { return 0; }

extern "C" int fn_023aca44(const void*) { return 0; }

extern "C" bool fn_023aca4c(void* p) { return true; }

extern "C" void* fn_023aca54(const void*) { return 0; }

extern "C" bool fn_023aca5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023aca70(void*) {}

extern "C" void* fn_023aca74(const void*, unsigned int) { return 0; }

extern "C" bool fn_023aca7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a5bc, data_1048a5c0, data_1009d0f8, Pointer,
                            data_10486d78, data_10486e2c, data_1009d0e8, Pointer, data_10485ed4,
                            data_10486d3c, data_1009d0d8, Pointer, data_10485ed0, data_10486d38,
                            data_1009d0c8);

extern "C" bool fn_023aca8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
