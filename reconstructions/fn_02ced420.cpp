#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490090, data_10491134, data_101db7a0,
                            Pointer, data_1048999c, data_104899a0, data_101db790,
                            Pointer, data_10487130, data_10487158, data_101db780,
                            Token, data_10485ed4, data_10486d3c, data_101db770,
                            Token, data_10485ed0, data_10486d38, data_101db760);

extern "C" bool fn_02ced420(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
