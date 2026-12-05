#include "botw/runtime_type_chain.h"

extern "C" bool fn_02004a98(void*) { return false; }

extern "C" bool fn_02004aa0(void*) { return false; }

extern "C" bool fn_02004aa8(void*) { return false; }

extern "C" void fn_0378dc60(int value, int result);

extern "C" void fn_02005050(int value, int index) { fn_0378dc60(value + 1996, index); }

extern "C" void fn_02005108(int value, int index) { fn_0378dc60(value + 2008, index); }

extern "C" bool fn_020074b0(void*) { return true; }

extern "C" bool fn_020074ec(void*) { return false; }

extern "C" const float data_10001adc;

extern "C" float fn_020074f8(void* p) { return data_10001adc; }

extern "C" bool fn_02007504(void*) { return false; }

extern "C" bool fn_0200750c(void*) { return false; }

extern "C" bool fn_0200751c(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104864c8, data_104864cc, data_10001abc, Pointer,
                            data_10485ce0, data_10485ce4, data_10001aac, Pointer, data_10485cd8,
                            data_10485cdc, data_10001a9c, Pointer, data_10485cd0, data_10485cd4,
                            data_10001a8c);

extern "C" bool fn_020076c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
