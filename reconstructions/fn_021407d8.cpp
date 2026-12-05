#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487c60, data_10487c64, data_1002b808,
                            Pointer, data_10487c40, data_10487c44, data_1002b7f8,
                            Pointer, data_10487c38, data_10487c3c, data_1002b7e8,
                            Token, data_10485ed4, data_10486d3c, data_1002b7d8,
                            Token, data_10485ed0, data_10486d38, data_1002b7c8);

extern "C" bool fn_021407d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
