#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aabc, data_1048aac0, data_100ad5e4,
                            Pointer, data_10489f20, data_10489f1c, data_100ad5d4,
                            Pointer, data_104875b8, data_104875bc, data_100ad5c4,
                            Token, data_10485ed4, data_10486d3c, data_100ad5b4,
                            Token, data_10485ed0, data_10486d38, data_100ad5a4);

extern "C" bool fn_0241184c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
