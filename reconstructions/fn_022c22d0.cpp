#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104897f4, data_104897f8, data_10074984,
                            Pointer, data_1048775c, data_10487758, data_10074974,
                            Pointer, data_10485ed4, data_10486d3c, data_10074964,
                            Pointer, data_10485ed0, data_10486d38, data_10074954);

extern "C" bool fn_022c22d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
