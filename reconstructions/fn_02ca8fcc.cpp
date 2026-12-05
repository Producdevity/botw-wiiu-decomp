#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff98, data_10491038, data_101d2f10,
                            Pointer, data_1048999c, data_104899a0, data_101d2f00,
                            Pointer, data_10487130, data_10487158, data_101d2ee0,
                            Token, data_10485ed4, data_10486d3c, data_101d2ed0,
                            Token, data_10485ed0, data_10486d38, data_101d2ec0);

extern "C" bool fn_02ca8fcc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
