#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c014, data_1048c018, data_100f8e14,
                            Pointer, data_1048c00c, data_1048c010, data_100f8e04,
                            Pointer, data_1048b5e0, data_1048b5e4, data_100f8de4,
                            Token, data_10485ed8, data_10486e88, data_100f8dd4,
                            Token, data_10485ed0, data_10486d38, data_100f8dc4);

extern "C" bool fn_02620538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
