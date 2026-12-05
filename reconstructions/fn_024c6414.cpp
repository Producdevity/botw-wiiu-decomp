#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b1f4, data_1048b1f8, data_100c841c,
                            Pointer, data_1048b1ec, data_1048b1f0, data_100c840c,
                            Pointer, data_1048b1e4, data_1048b1e8, data_100c83fc,
                            Token, data_10485ed8, data_10486e88, data_100c83ec,
                            Token, data_10485ed0, data_10486d38, data_100c83dc);

extern "C" bool fn_024c6414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
