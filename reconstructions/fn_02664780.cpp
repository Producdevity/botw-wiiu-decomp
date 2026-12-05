#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c2cc, data_1048c2d0, data_10103a6c,
                            Pointer, data_1048c2c4, data_1048c2c8, data_10103a5c,
                            Pointer, data_1048c2bc, data_1048c2c0, data_10103a2c,
                            Token, data_10485ed8, data_10486e88, data_10103a1c,
                            Token, data_10485ed0, data_10486d38, data_10103a0c);

extern "C" bool fn_02664780(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
