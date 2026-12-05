#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct State {
    unsigned value;
};
struct Object {
    unsigned char padding_0[448];
    const State* state;
    unsigned char padding_1c4[83];
    unsigned char mode;
};
} // namespace

extern "C" void fn_02bafa64(Object* object) {
    unsigned value = object->state->value;
    object->mode = value < 2u ? static_cast<unsigned char>(value) : 1;
}

extern "C" void fn_02bafbec(void* self, unsigned int* value, unsigned char* out) {
    unsigned int v = *value;
    unsigned char result = v;
    if (v >= 3) {
        result = 1;
    }
    *out = result;
}

extern "C" bool fn_02bb3740(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bb3784(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02bb37c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bb380c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bb3818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bb3824(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bb3830(void* p) { return false; }

extern "C" bool fn_02bb3838(void* p) { return false; }

extern "C" bool fn_02bb3840(void* p) { return true; }

extern "C" bool fn_02bb3848(void* p) { return false; }

extern "C" bool fn_02bb3850(void* p) { return true; }

extern "C" void* fn_02bb385c(void*, void*) { return 0; }

extern "C" int fn_02bb3864(const void*) { return 0; }

extern "C" bool fn_02bb386c(void* p) { return true; }

extern "C" void* fn_02bb3874(const void*) { return 0; }

extern "C" bool fn_02bb387c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bb3890(void*) {}

extern "C" void* fn_02bb3894(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bb3d4c(void*, const void*) { return true; }

extern "C" bool fn_02bb3d54(void* p) { return true; }

extern "C" bool fn_02bb3d5c(void* p) { return true; }

extern "C" bool fn_02bb3d64(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc30, data_10490594, data_101b65c0, Pointer,
                            data_1048fbf8, data_10490558, data_101b65b0, Pointer, data_1048fbdc,
                            data_10490534, data_101b65a0, Token, data_10485ed4, data_10486d3c,
                            data_101b6580, Token, data_10485ed0, data_10486d38, data_101b6570);

extern "C" bool fn_02bb3d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
