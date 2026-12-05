#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486784, data_10486788, data_10002924,
                            Pointer, data_1048678c, data_10486790, data_100028d4,
                            Pointer, data_10485ce0, data_10485ce4, data_100028c4,
                            Token, data_10485cd8, data_10485cdc, data_100028b4,
                            Token, data_10485cd0, data_10485cd4, data_1000283c);

extern "C" bool fn_0200be8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
