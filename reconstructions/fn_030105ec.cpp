#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491948, data_1049194c, data_102504e4,
                            Pointer, data_10486708, data_10486fec, data_102504d4,
                            Pointer, data_10486700, data_10486f80, data_102504c4,
                            Token, data_104866fc, data_10486f7c, data_102504b4,
                            Token, data_104866f8, data_10486f78, data_1025040c);

extern "C" bool fn_030105ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
