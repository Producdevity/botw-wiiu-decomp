#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487c58, data_10487c5c, data_1002b5e8,
                            Pointer, data_10487c40, data_10487c44, data_1002b578,
                            Pointer, data_10487c38, data_10487c3c, data_1002b568,
                            Token, data_10485ed4, data_10486d3c, data_1002b558,
                            Token, data_10485ed0, data_10486d38, data_1002b548);

extern "C" bool fn_02140084(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
