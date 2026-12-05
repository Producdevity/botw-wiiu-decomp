#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b814, data_1048b818, data_100daae8,
                            Pointer, data_1048b80c, data_1048b810, data_100daad8,
                            Pointer, data_1048b804, data_1048b808, data_100daac8,
                            Token, data_10485ed8, data_10486e88, data_100daab8,
                            Token, data_10485ed0, data_10486d38, data_100daaa8);

extern "C" bool fn_02543370(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
