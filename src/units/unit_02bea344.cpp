#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02be5f64(void* p) { *((unsigned char*)p + 0) = 0; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02be5f70(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" float data_101bbabc;

extern "C" void fn_02be6710(void* object) {
    float value = data_101bbabc;
    *(float*)((char*)object + 132) = value;
    *(float*)((char*)object + 136) = value;
}

extern "C" void fn_02e58d1c(int);

extern "C" void fn_02be6724(int value, int index) { fn_02e58d1c(index); }

extern "C" void* fn_02c0378c(void* holder);

extern "C" int fn_02c10888(void*);

extern "C" bool fn_02c10cd8(void*, unsigned);

extern "C" float data_101bbd7c;

namespace {
struct Rider {
    char padding_0[0x748];
    float value;
    char padding_74c[0x27];
    char flag;
};
struct Target {
    char padding_0[0x550];
    Rider rider;
};
struct Owner {
    char padding_0[0x10];
    char holder;
    char padding_11[0x47];
    float value;
    char padding_5c[0x166];
    unsigned char mode;
};
} // namespace

extern "C" void fn_02be672c(void* object, void* context) {
    ((Owner*)object)->value = data_101bbd7c;
    Target* target;
    Rider* rider;
    target = (Target*)fn_02c0378c(&((Owner*)object)->holder);
    if (target != 0) {
        rider = &target->rider;
        if ((((Owner*)object)->mode == 2) && (fn_02c10cd8(&rider->flag, 1U) != 0) &&
            (fn_02c10888(rider) != 0)) {
            ((Owner*)object)->value = rider->value;
        }
    }
}

extern "C" bool fn_02be6e4c(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" void fn_02be8b24(void* object, void* other) {
    *(unsigned char*)object = *(unsigned char*)other;
}

extern "C" bool fn_02bead68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bead74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bead80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bead8c(void* p) { return false; }

extern "C" bool fn_02bead94(void* p) { return false; }

extern "C" bool fn_02bead9c(void* p) { return true; }

extern "C" bool fn_02beada4(void* p) { return false; }

extern "C" bool fn_02beadac(void* p) { return false; }

extern "C" bool fn_02beadb4(void* p) { return true; }

extern "C" void* fn_02beadc0(void*, void*) { return 0; }

extern "C" int fn_02beadc8(const void*) { return 0; }

extern "C" bool fn_02beadd0(void* p) { return true; }

extern "C" void* fn_02beadd8(const void*) { return 0; }

extern "C" bool fn_02beade0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02beadf4(void*) {}

extern "C" void* fn_02beadf8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02beae00(void*, const void*) { return true; }

extern "C" bool fn_02beae08(void* p) { return true; }

extern "C" bool fn_02beae14(void* p) { return false; }

extern "C" bool fn_02beae1c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcd0, data_1049061c, data_101bbaf0, Pointer,
                            data_1048fbdc, data_10490534, data_101bbae0, Pointer, data_10485ed4,
                            data_10486d3c, data_101bbad0, Pointer, data_10485ed0, data_10486d38,
                            data_101bbac0);

extern "C" bool fn_02beae24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
