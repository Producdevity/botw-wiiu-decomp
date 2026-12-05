#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10491810, data_10495b2c, data_102f2b0c,
                            Pointer, data_10486700, data_10486f80, data_102f2afc,
                            Pointer, data_104866fc, data_10486f7c, data_102f2aec,
                            Pointer, data_104866f8, data_10486f78, data_102f2aac);

extern "C" bool fn_035ecd20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
