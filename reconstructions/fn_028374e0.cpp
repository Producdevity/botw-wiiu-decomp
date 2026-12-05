#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d4cc, data_1048d4d0, data_10141ad0,
                            Pointer, data_1048d4c4, data_1048d4c8, data_10141ac0,
                            Pointer, data_10486fb0, data_1048d4a0, data_10141ab0,
                            Token, data_10485ed8, data_10486e88, data_10141aa0,
                            Token, data_10485ed0, data_10486d38, data_10141a90);

extern "C" bool fn_028374e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
