#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491ff4, data_10491ff8, data_1022b304,
                            Pointer, data_10486708, data_10486fec, data_1022b2f4,
                            Pointer, data_10486700, data_10486f80, data_1022b2e4,
                            Token, data_104866fc, data_10486f7c, data_1022b2d4,
                            Token, data_104866f8, data_10486f78, data_1022b22c);

extern "C" bool fn_02f3cd04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
