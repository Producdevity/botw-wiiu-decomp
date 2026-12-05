#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dd28, data_1048dd24, data_1016107c,
                            Pointer, data_1048bb18, data_1048bb1c, data_1016101c,
                            Pointer, data_10485ed8, data_10486e88, data_1016100c,
                            Pointer, data_10485ed0, data_10486d38, data_10160ffc);

extern "C" bool fn_02909e84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
