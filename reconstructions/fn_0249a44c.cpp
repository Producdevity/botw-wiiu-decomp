#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b0f4, data_1048b0f8, data_100c3e68,
                            Pointer, data_1048b0ec, data_1048b0f0, data_100c3e58,
                            Pointer, data_104870d8, data_1048b0dc, data_100c3e48,
                            Token, data_10485cd8, data_10485cdc, data_100c3e38,
                            Token, data_10485cd0, data_10485cd4, data_100c3e28);

extern "C" bool fn_0249a44c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
