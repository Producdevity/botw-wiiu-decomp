#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048be54, data_1048be58, data_100f27d0,
                            Pointer, data_1048bc20, data_1048bc24, data_100f27c0,
                            Pointer, data_10485ed8, data_10486e88, data_100f27b0,
                            Pointer, data_10485ed0, data_10486d38, data_100f27a0);

extern "C" bool fn_025f5774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
