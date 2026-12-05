#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104876f0, data_104876f4, data_100b7060,
                            Pointer, data_10487388, data_10487384, data_100b7050,
                            Pointer, data_10487130, data_10487158, data_100b7040,
                            Token, data_10485ed4, data_10486d3c, data_100b7030,
                            Token, data_10485ed0, data_10486d38, data_100b7020);

extern "C" bool fn_02446b04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
