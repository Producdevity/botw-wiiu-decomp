#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488130, data_10488134, data_10037d48,
                            Pointer, data_1048710c, data_10487110, data_10037d38,
                            Pointer, data_10487104, data_10487108, data_10037d28,
                            Token, data_10485ed4, data_10486d3c, data_10037d08,
                            Token, data_10485ed0, data_10486d38, data_10037cf8);

extern "C" bool fn_02180ac0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
