#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489964, data_10489968, data_10078fcc,
                            Pointer, data_1048995c, data_10489960, data_10078fbc,
                            Pointer, data_1048994c, data_10489950, data_10078fac,
                            Token, data_10485ed4, data_10486d3c, data_10078f9c,
                            Token, data_10485ed0, data_10486d38, data_10078f8c);

extern "C" bool fn_022e1144(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
