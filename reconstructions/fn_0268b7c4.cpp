#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c4ac, data_1048c4b0, data_10109e38,
                            Pointer, data_1048b788, data_1048b78c, data_10109e28,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10109e18,
                            Token, data_10485ed8, data_10486e88, data_10109e08,
                            Token, data_10485ed0, data_10486d38, data_10109df8);

extern "C" bool fn_0268b7c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
