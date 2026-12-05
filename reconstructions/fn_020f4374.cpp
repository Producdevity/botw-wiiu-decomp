#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048778c, data_10487790, data_1001ee4c,
                            Pointer, data_10487784, data_10487788, data_1001ee3c,
                            Pointer, data_10485ed4, data_10486d3c, data_1001ee2c,
                            Pointer, data_10485ed0, data_10486d38, data_1001ee1c);

extern "C" bool fn_020f4374(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
