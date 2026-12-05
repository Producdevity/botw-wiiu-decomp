#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104880f8, data_104880fc, data_100370b8,
                            Pointer, data_10487388, data_10487384, data_100370a8,
                            Pointer, data_10487130, data_10487158, data_10037098,
                            Token, data_10485ed4, data_10486d3c, data_10037088,
                            Token, data_10485ed0, data_10486d38, data_10037078);

extern "C" bool fn_0217c3d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
