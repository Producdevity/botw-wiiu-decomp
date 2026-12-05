#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a45c, data_1048a460, data_100995b4,
                            Pointer, data_1048a454, data_1048a458, data_1009958c,
                            Pointer, data_1048a41c, data_1048a420, data_1009957c,
                            Token, data_10485ed4, data_10486d3c, data_1009956c,
                            Token, data_10485ed0, data_10486d38, data_1009955c);

extern "C" bool fn_0239d238(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
