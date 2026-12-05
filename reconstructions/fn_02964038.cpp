#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e188, data_1048e18c, data_1016eda0,
                            Pointer, data_1048bc20, data_1048bc24, data_1016ed90,
                            Pointer, data_10485ed8, data_10486e88, data_1016ed80,
                            Pointer, data_10485ed0, data_10486d38, data_1016ed70);

extern "C" bool fn_02964038(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
