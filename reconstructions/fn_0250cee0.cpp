#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b5a0, data_1048b5a4, data_100d3398,
                            Pointer, data_1048b598, data_1048b59c, data_100d3388,
                            Pointer, data_1048b590, data_1048b594, data_100d3378,
                            Token, data_10485ed8, data_10486e88, data_100d3368,
                            Token, data_10485ed0, data_10486d38, data_100d3358);

extern "C" bool fn_0250cee0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
