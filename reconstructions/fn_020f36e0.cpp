#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048776c, data_10487768, data_1001ea18,
                            Pointer, data_10487764, data_10487760, data_1001e9e0,
                            Pointer, data_1048775c, data_10487758, data_1001e9d0,
                            Token, data_10485ed4, data_10486d3c, data_1001e9c0,
                            Token, data_10485ed0, data_10486d38, data_1001e9b0);

extern "C" bool fn_020f36e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
