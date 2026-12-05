#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104889d0, data_104889d4, data_10056e8c,
                            Pointer, data_104889c8, data_104889cc, data_10056e7c,
                            Pointer, data_10488978, data_1048897c, data_10056e6c,
                            Token, data_10485ed4, data_10486d3c, data_10056e5c,
                            Token, data_10485ed0, data_10486d38, data_10056e4c);

extern "C" bool fn_0221712c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
