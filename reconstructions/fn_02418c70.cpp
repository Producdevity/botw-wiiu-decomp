#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ab24, data_1048ab28, data_100ae908,
                            Pointer, data_1048ab1c, data_1048ab20, data_100ae8f8,
                            Pointer, data_10485ed4, data_10486d3c, data_100ae8e8,
                            Pointer, data_10485ed0, data_10486d38, data_100ae8d8);

extern "C" bool fn_02418c70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
