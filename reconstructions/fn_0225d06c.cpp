#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489100, data_10489104, data_100644a8,
                            Pointer, data_1048778c, data_10487790, data_10064498,
                            Pointer, data_10487784, data_10487788, data_10064488,
                            Token, data_10485ed4, data_10486d3c, data_10064478,
                            Token, data_10485ed0, data_10486d38, data_10064468);

extern "C" bool fn_0225d06c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
