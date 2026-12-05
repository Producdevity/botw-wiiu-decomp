#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fedc, data_10490f80, data_101cd6dc,
                            Pointer, data_1048999c, data_104899a0, data_101cd6cc,
                            Pointer, data_10487130, data_10487158, data_101cd68c,
                            Token, data_10485ed4, data_10486d3c, data_101cd67c,
                            Token, data_10485ed0, data_10486d38, data_101cd66c);

extern "C" bool fn_02c85b14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
