#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_102d34fc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0350b168(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d34fc;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" void* fn_0350b228(void* p) { return (char*)p + 28; }

extern "C" bool fn_0350b230(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350b23c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350b248(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350b254(void* p) { return false; }

extern "C" bool fn_0350b25c(void* p) { return false; }

extern "C" bool fn_0350b264(void* p) { return true; }

extern "C" bool fn_0350b26c(void* p) { return false; }

extern "C" bool fn_0350b274(void* p) { return true; }

extern "C" void* fn_0350b280(void*, void*) { return 0; }

extern "C" int fn_0350b288(const void*) { return 0; }

extern "C" bool fn_0350b290(void* p) { return true; }

extern "C" void* fn_0350b298(const void*) { return 0; }

extern "C" bool fn_0350b2a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0350b2b4(void*) {}

extern "C" void* fn_0350b2b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350b2c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490118, data_10494098, data_102d34b4, Pointer,
                            data_10486d78, data_10486e2c, data_102d34a4, Pointer, data_10485ed4,
                            data_10486d3c, data_102d3494, Pointer, data_10485ed0, data_10486d38,
                            data_102d3484);

extern "C" bool fn_0350b2d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
