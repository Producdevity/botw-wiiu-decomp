#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104886dc, data_104886e0, data_10048830,
                            Pointer, data_104886d4, data_104886d8, data_10048820,
                            Pointer, data_10488680, data_1048867c, data_10048810,
                            Token, data_10485ed4, data_10486d3c, data_10048800,
                            Token, data_10485ed0, data_10486d38, data_100487f0);

extern "C" bool fn_021da05c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
