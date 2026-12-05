#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489858, data_1048985c, data_10075d1c,
                            Pointer, data_1048729c, data_104872a0, data_10075d0c,
                            Pointer, data_10487130, data_10487158, data_10075cd4,
                            Token, data_10485ed4, data_10486d3c, data_10075cc4,
                            Token, data_10485ed0, data_10486d38, data_10075cb4);

extern "C" bool fn_022c824c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
