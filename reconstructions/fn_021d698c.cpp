#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488694, data_10488698, data_100476f8,
                            Pointer, data_10488688, data_10488684, data_100476e8,
                            Pointer, data_10488680, data_1048867c, data_100476d8,
                            Token, data_10485ed4, data_10486d3c, data_100476c8,
                            Token, data_10485ed0, data_10486d38, data_100476b8);

extern "C" bool fn_021d698c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
