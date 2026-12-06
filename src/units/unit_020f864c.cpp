#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

extern "C" int fn_020f7874(void*);

namespace {
struct ActiveFlagOwner {
    char unknown_0[0x88];
    u8 active;
};
} // namespace

extern "C" u8 fn_020f7948(void* object) {
    ActiveFlagOwner* self = static_cast<ActiveFlagOwner*>(object);

    int result = 0;

    if (self->active != 0 && fn_020f7874(self) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020f86a0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_020f86cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f86d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f86e4(void* p) { return false; }

extern "C" bool fn_020f86ec(void* p) { return false; }

extern "C" bool fn_020f86f4(void* p) { return true; }

extern "C" bool fn_020f86fc(void* p) { return false; }

extern "C" bool fn_020f8704(void* p) { return false; }

extern "C" bool fn_020f870c(void* p) { return true; }

extern "C" void* fn_020f8718(void*, void*) { return 0; }

extern "C" int fn_020f8720(const void*) { return 0; }

extern "C" bool fn_020f8728(void* p) { return true; }

extern "C" void* fn_020f8730(const void*) { return 0; }

extern "C" bool fn_020f8738(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f874c(void*) {}

extern "C" void* fn_020f8750(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f8758(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104877d8, data_104877d4, data_1001f86c, Pointer,
                            data_10486f4c, data_10486f50, data_1001f85c, Pointer, data_10485ed4,
                            data_10486d3c, data_1001f84c, Pointer, data_10485ed0, data_10486d38,
                            data_1001f83c);

extern "C" bool fn_020f8760(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
