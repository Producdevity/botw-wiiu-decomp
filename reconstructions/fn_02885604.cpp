#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d858, data_1048d85c, data_1014d500,
                            Pointer, data_1048b558, data_1048b55c, data_1014d4f0,
                            Pointer, data_1048b490, data_1048b494, data_1014d4d0,
                            Token, data_10485ed8, data_10486e88, data_1014d4c0,
                            Token, data_10485ed0, data_10486d38, data_1014d4b0);

extern "C" bool fn_02885604(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
