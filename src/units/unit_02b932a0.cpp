#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02b906b8(void* p) { return true; }

extern "C" bool fn_02b906d0(void* p) { return false; }

extern "C" bool fn_02b906d8(void* p) { return true; }

namespace {
struct State {
    unsigned value;
};
struct Object {
    unsigned char padding_0[496];
    const State* state;
    unsigned char padding_1f4[12];
    unsigned char mode;
};
} // namespace

extern "C" void fn_02b916c8(Object* object) {
    unsigned value = object->state->value;
    object->mode = value < 2u ? static_cast<unsigned char>(value) : 0;
}

extern "C" bool fn_02b93584(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b93590(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b9359c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b935a8(void* p) { return false; }

extern "C" bool fn_02b935b0(void* p) { return false; }

extern "C" bool fn_02b935b8(void* p) { return true; }

extern "C" bool fn_02b935c0(void* p) { return false; }

extern "C" bool fn_02b935c8(void* p) { return false; }

extern "C" bool fn_02b935d0(void* p) { return true; }

extern "C" void* fn_02b935dc(void*, void*) { return 0; }

extern "C" int fn_02b935e4(const void*) { return 0; }

extern "C" bool fn_02b935ec(void* p) { return true; }

extern "C" void* fn_02b935f4(const void*) { return 0; }

extern "C" bool fn_02b935fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b93610(void*) {}

extern "C" void* fn_02b93614(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b9361c(void*, const void*) { return true; }

extern "C" bool fn_02b93624(void* p) { return true; }

extern "C" bool fn_02b9362c(void* p) { return false; }

extern "C" bool fn_02b93634(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbe4, data_1049053c, data_101b29a8, Pointer,
                            data_1048fbdc, data_10490534, data_101b2998, Pointer, data_10485ed4,
                            data_10486d3c, data_101b2978, Pointer, data_10485ed0, data_10486d38,
                            data_101b2968);

extern "C" bool fn_02b9363c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
