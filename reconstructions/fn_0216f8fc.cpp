#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487fdc, data_10487fe0, data_10034a78,
                            Pointer, data_10487fd4, data_10487fd8, data_10034a68,
                            Pointer, data_10487fcc, data_10487fd0, data_10034a58,
                            Token, data_10485ed4, data_10486d3c, data_10034a48,
                            Token, data_10485ed0, data_10486d38, data_10034a38);

extern "C" bool fn_0216f8fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
