#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104872fc, data_10487300, data_10015cac,
                            Pointer, data_104872f4, data_104872f8, data_10015c9c,
                            Pointer, data_10486f4c, data_10486f50, data_10015c8c,
                            Token, data_10485ed4, data_10486d3c, data_10015c7c,
                            Token, data_10485ed0, data_10486d38, data_10015c6c);

extern "C" bool fn_020bc024(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
