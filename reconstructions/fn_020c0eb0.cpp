#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487390, data_1048738c, data_10016aa4,
                            Pointer, data_10487388, data_10487384, data_10016a54,
                            Pointer, data_10487130, data_10487158, data_10016a44,
                            Token, data_10485ed4, data_10486d3c, data_10016a34,
                            Token, data_10485ed0, data_10486d38, data_10016a24);

extern "C" bool fn_020c0eb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
