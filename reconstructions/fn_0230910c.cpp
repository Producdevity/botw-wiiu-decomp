#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489c08, data_10489c0c, data_1008071c,
                            Pointer, data_10489128, data_1048912c, data_1008070c,
                            Pointer, data_10487130, data_10487158, data_100806fc,
                            Token, data_10485ed4, data_10486d3c, data_100806ec,
                            Token, data_10485ed0, data_10486d38, data_100806dc);

extern "C" bool fn_0230910c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
