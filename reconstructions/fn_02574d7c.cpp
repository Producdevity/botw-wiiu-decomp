#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048badc, data_1048bae0, data_100e2c90,
                            Pointer, data_1048baa8, data_1048baac, data_100e2c80,
                            Pointer, data_1048b8dc, data_1048b8d8, data_100e2c10,
                            Token, data_10485ed8, data_10486e88, data_100e2c00,
                            Token, data_10485ed0, data_10486d38, data_100e2bf0);

extern "C" bool fn_02574d7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
