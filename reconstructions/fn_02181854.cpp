#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487b30, data_10487b34, data_100382e8,
                            Pointer, data_10487388, data_10487384, data_100382d8,
                            Pointer, data_10487130, data_10487158, data_100382c8,
                            Token, data_10485ed4, data_10486d3c, data_100382b8,
                            Token, data_10485ed0, data_10486d38, data_100382a8);

extern "C" bool fn_02181854(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
