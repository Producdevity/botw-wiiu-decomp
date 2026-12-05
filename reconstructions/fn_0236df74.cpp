#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a1bc, data_1048a1b8, data_10091424,
                            Pointer, data_10487ea4, data_10487ea0, data_10091414,
                            Pointer, data_10485ed4, data_10486d3c, data_10091404,
                            Pointer, data_10485ed0, data_10486d38, data_100913f4);

extern "C" bool fn_0236df74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
