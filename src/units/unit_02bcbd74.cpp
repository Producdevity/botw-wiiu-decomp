#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bcaa6c(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02bcaa7c(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" bool fn_02bcac08(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" void fn_02bcad24(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02bcad34(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

extern "C" bool fn_02bcb340(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02bcbbe0(void* p) { return true; }

extern "C" unsigned data_1050e930;

extern "C" float data_1050e934;

extern "C" float data_1050e938;

extern "C" unsigned data_1050e93c;

extern "C" const float data_101b9368;

extern "C" const float data_101b936c;

extern "C" void fn_02bcbd74() {
    data_1050e930 = 0;
    data_1050e934 = data_101b9368;
    data_1050e938 = data_101b936c;
    data_1050e93c = 0x8004efu;
}

extern "C" bool fn_02bcbe50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bcbe94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bcbea0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bcbeac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bcbeb8(void* p) { return false; }

extern "C" bool fn_02bcbec0(void* p) { return false; }

extern "C" bool fn_02bcbec8(void* p) { return true; }

extern "C" bool fn_02bcbed0(void* p) { return false; }

extern "C" bool fn_02bcbed8(void* p) { return false; }

extern "C" bool fn_02bcbee0(void* p) { return true; }

extern "C" void* fn_02bcbeec(void*, void*) { return 0; }

extern "C" int fn_02bcbef4(const void*) { return 0; }

extern "C" bool fn_02bcbefc(void* p) { return true; }

extern "C" void* fn_02bcbf04(const void*) { return 0; }

extern "C" bool fn_02bcbf0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bcbf20(void*) {}

extern "C" void* fn_02bcbf24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bcc0bc(void*, const void*) { return true; }

extern "C" bool fn_02bcc0c4(void* p) { return true; }

extern "C" bool fn_02bcc0cc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc70, data_104905d4, data_101b931c, Pointer,
                            data_1048fbf8, data_10490558, data_101b930c, Pointer, data_1048fbdc,
                            data_10490534, data_101b92fc, Token, data_10485ed4, data_10486d3c,
                            data_101b92ec, Token, data_10485ed0, data_10486d38, data_101b92dc);

extern "C" bool fn_02bcc0d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02bcc218(void* p) { return false; }

extern "C" bool fn_02bcc224(void* p) { return true; }

extern "C" const float data_101b9370;

extern "C" float fn_02bcc22c(void* p) { return data_101b9370; }

extern "C" const float data_101b9374;

extern "C" float fn_02bcc238(void* p) { return data_101b9374; }

extern "C" const float data_101b9334;

extern "C" float fn_02bcc244(void* p) { return data_101b9334; }

extern "C" float fn_02bcc250(void* p) { return data_101b9334; }

extern "C" float fn_02bcc25c(void* p) { return data_101b9334; }

extern "C" const float data_101b9348;

extern "C" float fn_02bcc268(void* p) { return data_101b9348; }
