#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float data_101bab24;

extern "C" void fn_02bd8a20(void* object) { *(float*)((char*)object + 828) = data_101bab24; }

extern "C" void* fn_02c0378c(void* holder);

namespace {
struct Source {
    char unknown_0[0x9E8];
    float position[3];
};
struct Owner {
    char unknown_0[0x10];
    char holder;
    char unknown_11[0x2F];
    float first[3];
    float second[3];
    float third[3];
};
} // namespace

extern "C" int fn_02bd8a30(void* object, void* context) {
    void* source = fn_02c0378c(&((Owner*)object)->holder);
    if (source == 0) {
        return 0;
    }
    float* position = ((Source*)source)->position;
    ((Owner*)object)->first[0] = position[0];
    ((Owner*)object)->first[1] = position[1];
    ((Owner*)object)->first[2] = position[2];
    ((Owner*)object)->second[0] = position[0];
    ((Owner*)object)->second[1] = position[1];
    ((Owner*)object)->second[2] = position[2];
    ((Owner*)object)->third[0] = position[0];
    ((Owner*)object)->third[1] = position[1];
    ((Owner*)object)->third[2] = position[2];
    return 1;
}

extern "C" unsigned data_1050eda0;

extern "C" float data_1050eda4;

extern "C" float data_1050eda8;

extern "C" unsigned data_1050edac;

extern "C" const float data_101bab44;

extern "C" const float data_101bab48;

extern "C" void fn_02bd9568() {
    data_1050eda0 = 0;
    data_1050eda4 = data_101bab44;
    data_1050eda8 = data_101bab48;
    data_1050edac = 0x8004efu;
}

extern "C" bool fn_02bd9638(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bd9644(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bd9650(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bd965c(void* p) { return false; }

extern "C" bool fn_02bd9664(void* p) { return false; }

extern "C" bool fn_02bd966c(void* p) { return true; }

extern "C" bool fn_02bd9674(void* p) { return false; }

extern "C" bool fn_02bd967c(void* p) { return false; }

extern "C" bool fn_02bd9684(void* p) { return true; }

extern "C" void* fn_02bd9690(void*, void*) { return 0; }

extern "C" int fn_02bd9698(const void*) { return 0; }

extern "C" bool fn_02bd96a0(void* p) { return true; }

extern "C" void* fn_02bd96a8(const void*) { return 0; }

extern "C" bool fn_02bd96b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bd96c4(void*) {}

extern "C" void* fn_02bd96c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bd96d0(void*, const void*) { return true; }

extern "C" bool fn_02bd96dc(void* p) { return false; }

extern "C" bool fn_02bd96e4(void* p) { return true; }

extern "C" bool fn_02bd96f4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fcac, data_1049060c, data_101baae4, Pointer,
                            data_1048fc90, data_104905f4, data_101baaac, Pointer, data_1048fbdc,
                            data_10490534, data_101baa9c, Token, data_10485ed4, data_10486d3c,
                            data_101baa8c, Token, data_10485ed0, data_10486d38, data_101baa7c);

extern "C" bool fn_02bd9774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
