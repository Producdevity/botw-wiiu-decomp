#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492150, data_10492154, data_1024cfbc,
                            Pointer, data_10486708, data_10486fec, data_1024cfac,
                            Pointer, data_10486700, data_10486f80, data_1024cf9c,
                            Token, data_104866fc, data_10486f7c, data_1024cf8c,
                            Token, data_104866f8, data_10486f78, data_1024cf4c);

extern "C" bool fn_03001010(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
