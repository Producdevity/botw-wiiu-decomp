#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aab4, data_1048aab8, data_100ad274,
                            Pointer, data_10489f20, data_10489f1c, data_100ad264,
                            Pointer, data_104875b8, data_104875bc, data_100ad254,
                            Token, data_10485ed4, data_10486d3c, data_100ad244,
                            Token, data_10485ed0, data_10486d38, data_100ad234);

extern "C" bool fn_02410268(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
