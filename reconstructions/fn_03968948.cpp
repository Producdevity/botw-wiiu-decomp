#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487420, data_10497380, data_103451fc,
                            Pointer, data_10487404, data_1049667c, data_103451ec,
                            Pointer, data_104873f8, data_10495dd4, data_103451dc,
                            Pointer, data_10486300, data_10495dac, data_103451cc);

extern "C" bool fn_03968948(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
