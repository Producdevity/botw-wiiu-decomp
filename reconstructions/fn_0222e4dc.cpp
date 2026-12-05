#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488ec0, data_10488ebc, data_1005c584,
                            Pointer, data_104882a0, data_1048829c, data_1005c574,
                            Pointer, data_10485ed4, data_10486d3c, data_1005c564,
                            Pointer, data_10485ed0, data_10486d38, data_1005c554);

extern "C" bool fn_0222e4dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
