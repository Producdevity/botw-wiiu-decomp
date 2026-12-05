#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aaa4, data_1048aaa8, data_100acf38,
                            Pointer, data_10489094, data_10489090, data_100acf28,
                            Pointer, data_1048908c, data_10489088, data_100acf18,
                            Token, data_10485ed4, data_10486d3c, data_100acf08,
                            Token, data_10485ed0, data_10486d38, data_100acef8);

extern "C" bool fn_0240f870(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
