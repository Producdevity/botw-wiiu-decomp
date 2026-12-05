#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492254, data_10495b38, data_102f6184,
                            Pointer, data_10486700, data_10486f80, data_102f6174,
                            Pointer, data_104866fc, data_10486f7c, data_102f6164,
                            Pointer, data_104866f8, data_10486f78, data_102f6124);

extern "C" bool fn_035f71ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
