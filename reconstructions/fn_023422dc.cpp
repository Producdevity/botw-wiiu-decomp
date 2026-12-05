#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489140, data_10489144, data_10089dd0,
                            Pointer, data_1048778c, data_10487790, data_10089dc0,
                            Pointer, data_10487784, data_10487788, data_10089db0,
                            Token, data_10485ed4, data_10486d3c, data_10089da0,
                            Token, data_10485ed0, data_10486d38, data_10089d90);

extern "C" bool fn_023422dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
