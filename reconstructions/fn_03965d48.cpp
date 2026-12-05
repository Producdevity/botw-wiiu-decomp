#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048743c, data_10497358, data_103444cc,
                            Pointer, data_10487404, data_1049667c, data_103444bc,
                            Pointer, data_104873f8, data_10495dd4, data_103444ac,
                            Pointer, data_10486300, data_10495dac, data_1034449c);

extern "C" bool fn_03965d48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
