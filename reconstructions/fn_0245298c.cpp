#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aec4, data_1048aec8, data_100b9600,
                            Pointer, data_10487e98, data_10487e9c, data_100b95f0,
                            Pointer, data_10485ed4, data_10486d3c, data_100b95e0,
                            Pointer, data_10485ed0, data_10486d38, data_100b95d0);

extern "C" bool fn_0245298c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
