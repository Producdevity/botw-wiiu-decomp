#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048729c, data_104872a0, data_100b1768,
                            Pointer, data_10487130, data_10487158, data_100b1730,
                            Pointer, data_10485ed4, data_10486d3c, data_100b1720,
                            Pointer, data_10485ed0, data_10486d38, data_100b1710);

extern "C" bool fn_02426ae0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
