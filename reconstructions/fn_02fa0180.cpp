#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920b8, data_104920bc, data_1023bc6c,
                            Pointer, data_10486708, data_10486fec, data_1023bc5c,
                            Pointer, data_10486700, data_10486f80, data_1023bc4c,
                            Token, data_104866fc, data_10486f7c, data_1023bc3c,
                            Token, data_104866f8, data_10486f78, data_1023bbfc);

extern "C" bool fn_02fa0180(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
