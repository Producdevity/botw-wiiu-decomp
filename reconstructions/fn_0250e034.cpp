#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b5f0, data_1048b5f4, data_100d3a28,
                            Pointer, data_1048b5e8, data_1048b5ec, data_100d3a18,
                            Pointer, data_1048b5e0, data_1048b5e4, data_100d3a08,
                            Token, data_10485ed8, data_10486e88, data_100d39f8,
                            Token, data_10485ed0, data_10486d38, data_100d39e8);

extern "C" bool fn_0250e034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
