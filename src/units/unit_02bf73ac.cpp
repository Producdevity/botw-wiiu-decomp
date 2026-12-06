#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02bf2be8(void* p) { return false; }

extern "C" bool fn_02bf2bf0(void* p) { return true; }

extern "C" bool fn_02bf2bf8(void* p) { return false; }

extern "C" bool fn_02bf2c08(void* p) { return false; }

extern "C" int fn_02bf2c10(void* p) { return -1; }

extern "C" bool fn_02bf2c18(void* p) { return false; }

extern "C" bool fn_02bf2c24(void* p) { return false; }

extern "C" bool fn_02bf2c2c(void* p) { return false; }

extern "C" void fn_02bf307c(void* p) { *((unsigned char*)p + 0) = 0; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bf3088(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" float fn_02e58b34(float);

extern "C" float fn_02e58b64(float);

namespace {
struct ConvertedFloatSet {
    char unknown_0[364];
    float* source_16c;
    float* source_170;
    float* source_174;
    float* source_178;
    char unknown_17c[92];
    float result_1d8;
    float result_1dc;
    float result_1e0;
    float result_1e4;
};
} // namespace

extern "C" void fn_02bf33d4(void* object) {
    static_cast<ConvertedFloatSet*>(object)->result_1d8 =
        fn_02e58b34(*static_cast<ConvertedFloatSet*>(object)->source_16c);
    static_cast<ConvertedFloatSet*>(object)->result_1dc =
        fn_02e58b34(*static_cast<ConvertedFloatSet*>(object)->source_170);
    static_cast<ConvertedFloatSet*>(object)->result_1e0 =
        fn_02e58b64(*static_cast<ConvertedFloatSet*>(object)->source_174);
    static_cast<ConvertedFloatSet*>(object)->result_1e4 =
        fn_02e58b64(*static_cast<ConvertedFloatSet*>(object)->source_178);
}

extern "C" void fn_02bf343c(void* object) {
    *(float*)((char*)object + 204) =
        (*(float*)((char*)object + 476)) - (*(float*)((char*)object + 472));
}

extern "C" float data_101bc7f4;

extern "C" void fn_02bf3914(void* object) { *(float*)((char*)object + 132) = data_101bc7f4; }

extern "C" void fn_02e58d1c(int);

extern "C" void fn_02bf3924(int value, int index) { fn_02e58d1c(index); }

extern "C" void* fn_02c0378c(void* holder);

extern "C" int fn_02c10888(void*);

extern "C" bool fn_02c10cd8(void*, unsigned);

extern "C" float data_101bcab4;

namespace {
struct Rider {
    char unknown_0[0x748];
    float value;
    char unknown_74c[0x27];
    char flag;
};
struct Target {
    char unknown_0[0x550];
    Rider rider;
};
struct Owner {
    char unknown_0[0x10];
    char holder;
    char unknown_11[0x47];
    float value;
    char unknown_5c[0x18E];
    unsigned char mode;
};
} // namespace

extern "C" void fn_02bf392c(void* object, void* context) {
    ((Owner*)object)->value = data_101bcab4;
    Target* target;
    Rider* rider;
    target = (Target*)fn_02c0378c(&((Owner*)object)->holder);
    if (target != 0) {
        rider = &target->rider;
        if ((((Owner*)object)->mode == 1) && (fn_02c10cd8(&rider->flag, 1U) != 0) &&
            (fn_02c10888(rider) != 0)) {
            ((Owner*)object)->value = rider->value;
        }
    }
}

extern "C" bool fn_02bf3d24(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" void fn_02bf5ac0(void* object, void* other) {
    *(unsigned char*)object = *(unsigned char*)other;
}

extern "C" bool fn_02bf7dd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bf7ddc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bf7de8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bf7df4(void* p) { return false; }

extern "C" bool fn_02bf7dfc(void* p) { return false; }

extern "C" bool fn_02bf7e04(void* p) { return true; }

extern "C" bool fn_02bf7e0c(void* p) { return false; }

extern "C" bool fn_02bf7e14(void* p) { return false; }

extern "C" bool fn_02bf7e1c(void* p) { return true; }

extern "C" void* fn_02bf7e28(void*, void*) { return 0; }

extern "C" int fn_02bf7e30(const void*) { return 0; }

extern "C" bool fn_02bf7e38(void* p) { return true; }

extern "C" void* fn_02bf7e40(const void*) { return 0; }

extern "C" bool fn_02bf7e48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bf7e5c(void*) {}

extern "C" void* fn_02bf7e60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bf7e68(void*, const void*) { return true; }

extern "C" bool fn_02bf7e70(void* p) { return true; }

extern "C" bool fn_02bf7e7c(void* p) { return false; }

extern "C" bool fn_02bf7e84(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcd8, data_1049062c, data_101bc828, Pointer,
                            data_1048fbdc, data_10490534, data_101bc818, Pointer, data_10485ed4,
                            data_10486d3c, data_101bc808, Pointer, data_10485ed0, data_10486d38,
                            data_101bc7f8);

extern "C" bool fn_02bf7e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
