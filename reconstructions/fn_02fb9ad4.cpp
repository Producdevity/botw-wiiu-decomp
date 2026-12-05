#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486fe4, data_10486fe8, data_10241b3c,
                            Pointer, data_10486708, data_10486fec, data_10241b2c,
                            Pointer, data_10486700, data_10486f80, data_10241b1c,
                            Token, data_104866fc, data_10486f7c, data_10241b0c,
                            Token, data_104866f8, data_10486f78, data_10241acc);

extern "C" bool fn_02fb9ad4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
