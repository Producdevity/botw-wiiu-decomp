#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920a8, data_104920ac, data_1023af04,
                            Pointer, data_10486708, data_10486fec, data_1023aef4,
                            Pointer, data_10486700, data_10486f80, data_1023aee4,
                            Token, data_104866fc, data_10486f7c, data_1023aed4,
                            Token, data_104866f8, data_10486f78, data_1023ae94);

extern "C" bool fn_02f9e3c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
