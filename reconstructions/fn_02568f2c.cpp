#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ba7c, data_1048ba78, data_100e1658,
                            Pointer, data_1048ba74, data_1048ba70, data_100e1648,
                            Pointer, data_1048b1a4, data_1048b1a8, data_100e1628,
                            Token, data_10485ed8, data_10486e88, data_100e1618,
                            Token, data_10485ed0, data_10486d38, data_100e1608);

extern "C" bool fn_02568f2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
