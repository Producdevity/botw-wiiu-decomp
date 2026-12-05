#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491830, data_10491834, data_1024ac64,
                            Pointer, data_10486708, data_10486fec, data_1024ac54,
                            Pointer, data_10486700, data_10486f80, data_1024ac44,
                            Token, data_104866fc, data_10486f7c, data_1024ac34,
                            Token, data_104866f8, data_10486f78, data_1024ab7c);

extern "C" bool fn_02ff9900(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
