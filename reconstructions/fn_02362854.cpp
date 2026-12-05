#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a110, data_1048a10c, data_1008f85c,
                            Pointer, data_104895e8, data_104895ec, data_1008f84c,
                            Pointer, data_104895e0, data_104895e4, data_1008f83c,
                            Token, data_10485ed4, data_10486d3c, data_1008f82c,
                            Token, data_10485ed0, data_10486d38, data_1008f81c);

extern "C" bool fn_02362854(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
