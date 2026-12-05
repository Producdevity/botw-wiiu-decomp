#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048beb4, data_1048beb8, data_100f3dc4,
                            Pointer, data_1048beac, data_1048beb0, data_100f3db4,
                            Pointer, data_1048bea4, data_1048bea8, data_100f3da4,
                            Token, data_10485ed8, data_10486e88, data_100f3d94,
                            Token, data_10485ed0, data_10486d38, data_100f3d84);

extern "C" bool fn_025fd0ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
