#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488b90, data_10488b94, data_10054914,
                            Pointer, data_10487928, data_10487924, data_10054904,
                            Pointer, data_10487920, data_1048791c, data_100548f4,
                            Token, data_10485ed4, data_10486d3c, data_100548e4,
                            Token, data_10485ed0, data_10486d38, data_100548d4);

extern "C" bool fn_0220e30c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
