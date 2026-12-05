#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048bac0, data_1048babc, data_100e2910,
                            Pointer, data_1048baa8, data_1048baac, data_100e2900,
                            Pointer, data_1048b8dc, data_1048b8d8, data_100e2890,
                            Token, data_10485ed8, data_10486e88, data_100e2880,
                            Token, data_10485ed0, data_10486d38, data_100e2870);

extern "C" bool fn_0256f3f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
