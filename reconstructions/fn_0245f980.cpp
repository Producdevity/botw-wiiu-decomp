#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048af90, data_1048af94, data_100bb9d8,
                            Pointer, data_10488744, data_10488748, data_100bb9c8,
                            Pointer, data_104875b8, data_104875bc, data_100bb9b8,
                            Token, data_10485ed4, data_10486d3c, data_100bb9a8,
                            Token, data_10485ed0, data_10486d38, data_100bb998);

extern "C" bool fn_0245f980(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
