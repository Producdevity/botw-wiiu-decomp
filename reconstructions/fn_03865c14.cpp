#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104873ec, data_10495dcc, data_10328778,
                            Pointer, data_104873e8, data_10495dc8, data_10328768,
                            Pointer, data_104873e4, data_10495dc4, data_10328758,
                            Pointer, data_10486300, data_10495dac, data_10328748);

extern "C" bool fn_03865c14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
