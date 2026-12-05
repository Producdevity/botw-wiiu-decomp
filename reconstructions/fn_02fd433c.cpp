#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049201c, data_10492018, data_102458b4,
                            Pointer, data_10486708, data_10486fec, data_102458a4,
                            Pointer, data_10486700, data_10486f80, data_10245894,
                            Token, data_104866fc, data_10486f7c, data_10245884,
                            Token, data_104866f8, data_10486f78, data_102457dc);

extern "C" bool fn_02fd433c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
