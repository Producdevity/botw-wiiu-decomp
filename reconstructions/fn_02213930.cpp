#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488c38, data_10488c3c, data_10056060,
                            Pointer, data_10488c28, data_10488c2c, data_10056050,
                            Pointer, data_10487c80, data_10487c84, data_10056040,
                            Token, data_10485ed4, data_10486d3c, data_10056030,
                            Token, data_10485ed0, data_10486d38, data_10056020);

extern "C" bool fn_02213930(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
