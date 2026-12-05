#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aaac, data_1048aab0, data_100ad110,
                            Pointer, data_10489f20, data_10489f1c, data_100ad100,
                            Pointer, data_104875b8, data_104875bc, data_100ad0f0,
                            Token, data_10485ed4, data_10486d3c, data_100ad0e0,
                            Token, data_10485ed0, data_10486d38, data_100ad0d0);

extern "C" bool fn_0240fbbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
