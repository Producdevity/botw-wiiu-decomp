#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488c98, data_10488c9c, data_10056c98,
                            Pointer, data_104889c8, data_104889cc, data_10056c88,
                            Pointer, data_10488978, data_1048897c, data_10056c78,
                            Token, data_10485ed4, data_10486d3c, data_10056c68,
                            Token, data_10485ed0, data_10486d38, data_10056c58);

extern "C" bool fn_02216d54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
