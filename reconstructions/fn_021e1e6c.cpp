#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104887a4, data_104887a8, data_1004a878,
                            Pointer, data_10487364, data_10487368, data_1004a868,
                            Pointer, data_1048735c, data_10487360, data_1004a858,
                            Token, data_10485ed4, data_10486d3c, data_1004a848,
                            Token, data_10485ed0, data_10486d38, data_1004a838);

extern "C" bool fn_021e1e6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
