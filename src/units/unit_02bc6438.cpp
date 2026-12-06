#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef signed char s8;

typedef unsigned char u8;

typedef int s32;

namespace {
struct ValidatedSourceResult {
    char unknown_0[0x28];
    s32* source;
    s8 result;
};
} // namespace

extern "C" int fn_02c10774(int);

extern "C" void fn_02bc6348(void* object) {
    s32 value;
    s32 result;
    value = *static_cast<ValidatedSourceResult*>(object)->source;
    result = fn_02c10774(value);
    if (result != 0) {
        result = (u8)value;
    }
    static_cast<ValidatedSourceResult*>(object)->result = result;
}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_101b88d8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02bc63f8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101b88d8;
    }
    fn_030e9b44(self, (char*)self + 40, &key);
}

extern "C" bool fn_02bc64f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc6504(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc6510(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc651c(void*) { return false; }

extern "C" bool fn_02bc6524(void*) { return false; }

extern "C" bool fn_02bc652c(void* p) { return false; }

extern "C" bool fn_02bc6534(void* p) { return false; }

extern "C" bool fn_02bc653c(void*) { return true; }

extern "C" void fn_02bc6544(void*) {}

extern "C" void* fn_02bc6548(void*, void*) { return 0; }

extern "C" int fn_02bc6550(const void*) { return 0; }

extern "C" bool fn_02bc6558(void*, void*, void*) { return true; }

extern "C" void* fn_02bc6560(const void*) { return 0; }

extern "C" bool fn_02bc6568(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc657c(void*) {}

extern "C" void* fn_02bc6580(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc6588(void*, const void*) { return true; }

extern "C" bool fn_02bc6590(void* p) { return true; }

extern "C" bool fn_02bc65a4(void* p) { return false; }

extern "C" bool fn_02bc65ac(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fc68, data_104905cc, data_101b88c8, Pointer,
                            data_1048fbdc, data_10490534, data_101b88b8, Pointer, data_10485ed4,
                            data_10486d3c, data_101b88a8, Pointer, data_10485ed0, data_10486d38,
                            data_101b8898);

extern "C" bool fn_02bc65b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
