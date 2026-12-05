#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aaa0, data_1048aa9c, data_100acc08,
                            Pointer, data_1048aa8c, data_1048aa90, data_100acbf8,
                            Pointer, data_1048aa84, data_1048aa88, data_100acbe8,
                            Token, data_10485ed4, data_10486d3c, data_100acbd8,
                            Token, data_10485ed0, data_10486d38, data_100acbc8);

extern "C" bool fn_0240e7b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
