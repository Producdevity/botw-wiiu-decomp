#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff30, data_10490fd0, data_101cfef8,
                            Pointer, data_1048999c, data_104899a0, data_101cfee8,
                            Pointer, data_10487130, data_10487158, data_101cfed8,
                            Token, data_10485ed4, data_10486d3c, data_101cfec8,
                            Token, data_10485ed0, data_10486d38, data_101cfeb8);

extern "C" bool fn_02c949ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
