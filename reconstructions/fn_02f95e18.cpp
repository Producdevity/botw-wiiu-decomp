#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492084, data_10492088, data_102387a4,
                            Pointer, data_10486708, data_10486fec, data_10238794,
                            Pointer, data_10486700, data_10486f80, data_10238784,
                            Token, data_104866fc, data_10486f7c, data_10238774,
                            Token, data_104866f8, data_10486f78, data_10238734);

extern "C" bool fn_02f95e18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
