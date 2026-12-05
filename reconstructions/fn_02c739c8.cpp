#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fea0, data_10490f1c, data_101cadf0,
                            Pointer, data_1048999c, data_104899a0, data_101cade0,
                            Pointer, data_10487130, data_10487158, data_101cadd0,
                            Token, data_10485ed4, data_10486d3c, data_101cadc0,
                            Token, data_10485ed0, data_10486d38, data_101cadb0);

extern "C" bool fn_02c739c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
