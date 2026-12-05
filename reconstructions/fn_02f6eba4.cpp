#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486710, data_104917f0, data_1022f5d0,
                            Pointer, data_10486708, data_10486fec, data_1022f5c0,
                            Pointer, data_10486700, data_10486f80, data_1022f5b0,
                            Token, data_104866fc, data_10486f7c, data_1022f5a0,
                            Token, data_104866f8, data_10486f78, data_1022f318);

extern "C" bool fn_02f6eba4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
