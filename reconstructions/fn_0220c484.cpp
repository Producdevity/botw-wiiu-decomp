#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488b50, data_10488b54, data_10053ee0,
                            Pointer, data_10488b30, data_10488b34, data_10053ed0,
                            Pointer, data_10487c80, data_10487c84, data_10053eb0,
                            Token, data_10485ed4, data_10486d3c, data_10053ea0,
                            Token, data_10485ed0, data_10486d38, data_10053e90);

extern "C" bool fn_0220c484(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
