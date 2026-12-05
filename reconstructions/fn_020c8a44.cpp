#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104874d4, data_104874d0, data_100182a8,
                            Pointer, data_10487364, data_10487368, data_10018298,
                            Pointer, data_1048735c, data_10487360, data_10018288,
                            Token, data_10485ed4, data_10486d3c, data_10018278,
                            Token, data_10485ed0, data_10486d38, data_10018268);

extern "C" bool fn_020c8a44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
