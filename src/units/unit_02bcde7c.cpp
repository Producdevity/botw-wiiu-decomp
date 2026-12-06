#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct State {
    unsigned value;
};
struct Object {
    unsigned char unknown_0[124];
    const State* state;
    unsigned char unknown_80[20];
    unsigned char mode;
};
} // namespace

extern "C" void fn_02bcd39c(Object* object) {
    unsigned value = object->state->value;
    unsigned char mode = static_cast<unsigned char>(value);
    if (value >= 3u)
        mode = 1;
    object->mode = mode;
}

extern "C" unsigned data_1050e950;

extern "C" float data_1050e954;

extern "C" float data_1050e958;

extern "C" unsigned data_1050e95c;

extern "C" const float data_101b9950;

extern "C" const float data_101b9954;

extern "C" void fn_02bcde7c() {
    data_1050e950 = 0;
    data_1050e954 = data_101b9950;
    data_1050e958 = data_101b9954;
    data_1050e95c = 0x8004efu;
}

extern "C" bool fn_02bcdf4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bcdf90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bcdfd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bcdfe0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bcdfec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bcdff8(void* p) { return false; }

extern "C" bool fn_02bce000(void* p) { return false; }

extern "C" bool fn_02bce008(void* p) { return true; }

extern "C" bool fn_02bce010(void* p) { return false; }

extern "C" bool fn_02bce018(void* p) { return false; }

extern "C" bool fn_02bce020(void* p) { return true; }

extern "C" void* fn_02bce02c(void*, void*) { return 0; }

extern "C" int fn_02bce034(const void*) { return 0; }

extern "C" bool fn_02bce03c(void* p) { return true; }

extern "C" void* fn_02bce044(const void*) { return 0; }

extern "C" bool fn_02bce04c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bce060(void*) {}

extern "C" void* fn_02bce064(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bce38c(void*, const void*) { return true; }

extern "C" bool fn_02bce394(void* p) { return true; }

extern "C" bool fn_02bce39c(void* p) { return true; }

extern "C" bool fn_02bce3a8(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc7c, data_104905e0, data_101b98fc, Pointer,
                            data_1048fbf8, data_10490558, data_101b98ec, Pointer, data_1048fbdc,
                            data_10490534, data_101b98dc, Token, data_10485ed4, data_10486d3c,
                            data_101b98cc, Token, data_10485ed0, data_10486d38, data_101b98bc);

extern "C" bool fn_02bce3b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
