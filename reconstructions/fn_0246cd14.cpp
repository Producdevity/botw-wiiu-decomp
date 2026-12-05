#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048adf0, data_1048adec, data_100be060,
                            Pointer, data_104896a0, data_104896a4, data_100be050,
                            Pointer, data_10489698, data_1048969c, data_100be040,
                            Token, data_10485ed4, data_10486d3c, data_100be030,
                            Token, data_10485ed0, data_10486d38, data_100be020);

extern "C" bool fn_0246cd14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
