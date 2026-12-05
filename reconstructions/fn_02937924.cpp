#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048e070, data_1048e074, data_1016ace4,
                            Pointer, data_1048dea8, data_1048dea4, data_1016acd4,
                            Pointer, data_1048cba8, data_1048cbac, data_1016acc4,
                            Token, data_10485ed8, data_10486e88, data_1016acb4,
                            Token, data_10485ed0, data_10486d38, data_1016aca4);

extern "C" bool fn_02937924(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
