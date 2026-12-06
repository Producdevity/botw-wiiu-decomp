#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b96844(void* p) { *((unsigned char*)p + 0) = 0; }

struct Opaque_02b96850 {
    unsigned char value;
};

extern "C" void fn_02b96850(Opaque_02b96850* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02b96b28(int);

extern "C" void fn_02b96b68(int value) { fn_02b96b28(value); }

extern "C" bool fn_02b96c2c(void* p) { return *(unsigned*)(*(char**)((char*)p + 448) + 0) == 1u; }

extern "C" float fn_02b971ec(const float* values) { return values[35]; }

extern "C" float data_101b326c;

extern "C" float fn_02b971f4(void* object) {
    return (*(float*)((char*)object + 140)) * data_101b326c;
}

extern "C" bool fn_02b976dc(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02b9781c(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" void fn_02b99eb8(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

namespace {
struct SourceFlagOwner {
    char unknown_0[0x1BC];
    unsigned int* source;
    char unknown_1c0[0x22];
    char flag;
};
} // namespace

extern "C" void fn_02b9a028(void* object) {
    SourceFlagOwner* self = static_cast<SourceFlagOwner*>(object);
    unsigned int value = *self->source;
    if (value < 2) {
        self->flag = value;
    }
}

extern "C" void fn_02e5c1a8(int);

extern "C" void fn_02b9b244(int value) { fn_02e5c1a8(value); }

extern "C" void fn_02b9b894(void* object, void* other) {
    *(unsigned char*)object = *(unsigned char*)other;
}

extern "C" bool fn_02b9de0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b9de18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b9de24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b9de30(void* p) { return false; }

extern "C" bool fn_02b9de38(void* p) { return false; }

extern "C" bool fn_02b9de40(void* p) { return true; }

extern "C" bool fn_02b9de48(void* p) { return false; }

extern "C" bool fn_02b9de50(void* p) { return false; }

extern "C" bool fn_02b9de58(void* p) { return true; }

extern "C" void* fn_02b9de64(void*, void*) { return 0; }

extern "C" int fn_02b9de6c(const void*) { return 0; }

extern "C" bool fn_02b9de74(void* p) { return true; }

extern "C" void* fn_02b9de7c(const void*) { return 0; }

extern "C" bool fn_02b9de84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b9de98(void*) {}

extern "C" void* fn_02b9de9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b9dea4(void*, const void*) { return true; }

extern "C" bool fn_02b9deac(void* p) { return true; }

extern "C" bool fn_02b9deb8(void* p) { return false; }

extern "C" bool fn_02b9dec0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbec, data_10490544, data_101b3044, Pointer,
                            data_1048fbdc, data_10490534, data_101b3034, Pointer, data_10485ed4,
                            data_10486d3c, data_101b3014, Pointer, data_10485ed0, data_10486d38,
                            data_101b3004);

extern "C" bool fn_02b9dec8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
