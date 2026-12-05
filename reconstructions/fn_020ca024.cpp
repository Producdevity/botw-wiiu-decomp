#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104874ec, data_104874e8, data_100185d4,
                            Pointer, data_10487364, data_10487368, data_100185c4,
                            Pointer, data_1048735c, data_10487360, data_100185b4,
                            Token, data_10485ed4, data_10486d3c, data_100185a4,
                            Token, data_10485ed0, data_10486d38, data_10018594);

extern "C" bool fn_020ca024(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
