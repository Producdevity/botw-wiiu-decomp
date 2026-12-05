#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03961f08(void*, void*, void*, void*);

extern "C" s32 data_10328978;

extern "C" s32** fn_03865d10(s32** object, void* first, void* second, void* third) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0xcU)), ((result == 0) == 0))) {
        fn_03961f08(result, first, second, third);
        *result = &data_10328978;
    }
    return result;
}

extern "C" void fn_03711eb0(void*);

extern "C" void fn_039628f0(int, void*, int, int);

extern "C" void fn_03865d94(int context, int* slot, int second, int third) {
    fn_03711eb0((void*)(*slot));
    fn_039628f0(context, slot, second, third);
}

extern "C" const float data_10328974;

extern "C" float fn_03866094(void* p) { return data_10328974; }

extern "C" int fn_038660a4(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048745c, data_1049666c, data_10328948, Pointer,
                            data_10487448, data_10496658, data_10328938, Pointer, data_104873f8,
                            data_10495dd4, data_10328928, Pointer, data_10486300, data_10495dac,
                            data_10328918);

extern "C" bool fn_038660b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
