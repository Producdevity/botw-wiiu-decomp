#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct State {
    unsigned value;
};
struct Object {
    unsigned char unknown_0[168];
    const State* state;
    unsigned char unknown_ac[17];
    unsigned char mode;
};
} // namespace

extern "C" void fn_02bac5a0(Object* object) {
    unsigned value = object->state->value;
    object->mode = value < 2u ? static_cast<unsigned char>(value) : 0;
}

extern "C" unsigned data_1050e55c;

extern "C" float data_1050e560;

extern "C" float data_1050e564;

extern "C" unsigned data_1050e568;

extern "C" const float data_101b6198;

extern "C" const float data_101b619c;

extern "C" void fn_02bae244() {
    data_1050e55c = 0;
    data_1050e560 = data_101b6198;
    data_1050e564 = data_101b619c;
    data_1050e568 = 0x8004efu;
}

extern "C" bool fn_02bae314(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bae358(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bae39c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bae3e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bae3ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bae3f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bae404(void* p) { return false; }

extern "C" bool fn_02bae40c(void* p) { return false; }

extern "C" bool fn_02bae414(void* p) { return true; }

extern "C" bool fn_02bae41c(void* p) { return false; }

extern "C" bool fn_02bae424(void* p) { return false; }

extern "C" bool fn_02bae42c(void* p) { return true; }

extern "C" void* fn_02bae438(void*, void*) { return 0; }

extern "C" int fn_02bae440(const void*) { return 0; }

extern "C" bool fn_02bae448(void* p) { return true; }

extern "C" void* fn_02bae450(const void*) { return 0; }

extern "C" bool fn_02bae458(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bae46c(void*) {}

extern "C" void* fn_02bae470(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bae928(void*, const void*) { return true; }

extern "C" bool fn_02bae930(void* p) { return true; }

extern "C" bool fn_02bae938(void* p) { return true; }

extern "C" bool fn_02bae944(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc24, data_10490588, data_101b60f0, Pointer,
                            data_1048fbf8, data_10490558, data_101b60e0, Pointer, data_1048fbdc,
                            data_10490534, data_101b60d0, Token, data_10485ed4, data_10486d3c,
                            data_101b60c0, Token, data_10485ed0, data_10486d38, data_101b60b0);

extern "C" bool fn_02bae94c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
