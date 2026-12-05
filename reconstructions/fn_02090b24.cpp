#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048716c, data_10487170, data_10011940,
                            Pointer, data_10487160, data_1048715c, data_10011930,
                            Pointer, data_10487130, data_10487158, data_10011920,
                            Token, data_10485ed4, data_10486d3c, data_10011910,
                            Token, data_10485ed0, data_10486d38, data_10011900);

extern "C" bool fn_02090b24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
