#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048737c, data_10487380, data_10016908,
                            Pointer, data_10487374, data_10487378, data_100168f8,
                            Pointer, data_10485ed4, data_10486d3c, data_100168e8,
                            Pointer, data_10485ed0, data_10486d38, data_100168d8);

extern "C" bool fn_020bf810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
