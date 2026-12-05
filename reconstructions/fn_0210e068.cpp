#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487904, data_10487908, data_1002382c,
                            Pointer, data_104877b0, data_104877ac, data_1002381c,
                            Pointer, data_104877a0, data_1048779c, data_1002380c,
                            Token, data_10485ed4, data_10486d3c, data_100237fc,
                            Token, data_10485ed0, data_10486d38, data_100237ec);

extern "C" bool fn_0210e068(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
