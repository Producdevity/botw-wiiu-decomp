#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488e84, data_10488e88, data_1005b89c,
                            Pointer, data_10488e7c, data_10488e80, data_1005b88c,
                            Pointer, data_10488978, data_1048897c, data_1005b87c,
                            Token, data_10485ed4, data_10486d3c, data_1005b86c,
                            Token, data_10485ed0, data_10486d38, data_1005b85c);

extern "C" bool fn_022287b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
