#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048df54, data_1048df58, data_10168570,
                            Pointer, data_1048df4c, data_1048df50, data_10168560,
                            Pointer, data_1048cf60, data_1048cf5c, data_10168550,
                            Token, data_10485ed8, data_10486e88, data_10168540,
                            Token, data_10485ed0, data_10486d38, data_10168530);

extern "C" bool fn_0292bc98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
