#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b258, data_1048b254, data_100c8f68,
                            Pointer, data_1048b250, data_1048b24c, data_100c8f58,
                            Pointer, data_1048b248, data_1048b244, data_100c8f48,
                            Token, data_10485ed8, data_10486e88, data_100c8f38,
                            Token, data_10485ed0, data_10486d38, data_100c8f28);

extern "C" bool fn_024cc3d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
