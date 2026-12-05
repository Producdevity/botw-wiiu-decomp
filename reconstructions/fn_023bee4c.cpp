#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a6c8, data_1048a6c4, data_100a0678,
                            Pointer, data_10489210, data_1048920c, data_100a0668,
                            Pointer, data_10487130, data_10487158, data_100a0658,
                            Token, data_10485ed4, data_10486d3c, data_100a0648,
                            Token, data_10485ed0, data_10486d38, data_100a0638);

extern "C" bool fn_023bee4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
