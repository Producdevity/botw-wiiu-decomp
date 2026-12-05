#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489168, data_1048916c, data_100a672c,
                            Pointer, data_10487388, data_10487384, data_100a671c,
                            Pointer, data_10487130, data_10487158, data_100a670c,
                            Token, data_10485ed4, data_10486d3c, data_100a66fc,
                            Token, data_10485ed0, data_10486d38, data_100a66ec);

extern "C" bool fn_023e8110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
