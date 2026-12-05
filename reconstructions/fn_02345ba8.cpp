#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489f9c, data_10489fa0, data_1008af30,
                            Pointer, data_10488744, data_10488748, data_1008af20,
                            Pointer, data_104875b8, data_104875bc, data_1008af10,
                            Token, data_10485ed4, data_10486d3c, data_1008af00,
                            Token, data_10485ed0, data_10486d38, data_1008aef0);

extern "C" bool fn_02345ba8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
