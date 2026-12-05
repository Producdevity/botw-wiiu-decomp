#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488a64, data_10488a68, data_10051250,
                            Pointer, data_104888d4, data_104888d8, data_10051240,
                            Pointer, data_104888cc, data_104888d0, data_10051230,
                            Token, data_10485ed4, data_10486d3c, data_10051220,
                            Token, data_10485ed0, data_10486d38, data_10051210);

extern "C" bool fn_021ff2dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
