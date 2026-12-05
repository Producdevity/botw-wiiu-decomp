#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489f34, data_10489f38, data_1008968c,
                            Pointer, data_10489f2c, data_10489f30, data_1008967c,
                            Pointer, data_10487130, data_10487158, data_1008966c,
                            Token, data_10485ed4, data_10486d3c, data_1008965c,
                            Token, data_10485ed0, data_10486d38, data_1008964c);

extern "C" bool fn_023408b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
