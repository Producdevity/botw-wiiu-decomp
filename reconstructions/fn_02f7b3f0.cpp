#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104916f8, data_10491804, data_1023115c,
                            Pointer, data_10486708, data_10486fec, data_1023110c,
                            Pointer, data_10486700, data_10486f80, data_102310fc,
                            Token, data_104866fc, data_10486f7c, data_102310ec,
                            Token, data_104866f8, data_10486f78, data_10230edc);

extern "C" bool fn_02f7b3f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
