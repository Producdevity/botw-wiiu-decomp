#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a9b0, data_1048a9b4, data_100aa53c,
                            Pointer, data_10487388, data_10487384, data_100aa52c,
                            Pointer, data_10487130, data_10487158, data_100aa51c,
                            Token, data_10485ed4, data_10486d3c, data_100aa50c,
                            Token, data_10485ed0, data_10486d38, data_100aa4fc);

extern "C" bool fn_0240121c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
