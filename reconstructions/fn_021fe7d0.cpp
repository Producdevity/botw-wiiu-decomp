#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488a54, data_10488a58, data_10050f6c,
                            Pointer, data_10488a4c, data_10488a50, data_10050f5c,
                            Pointer, data_10487c80, data_10487c84, data_10050f4c,
                            Token, data_10485ed4, data_10486d3c, data_10050f3c,
                            Token, data_10485ed0, data_10486d38, data_10050f2c);

extern "C" bool fn_021fe7d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
