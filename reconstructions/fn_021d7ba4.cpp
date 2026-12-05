#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104886b4, data_104886b8, data_10047de4,
                            Pointer, data_10488688, data_10488684, data_10047dd4,
                            Pointer, data_10488680, data_1048867c, data_10047dc4,
                            Token, data_10485ed4, data_10486d3c, data_10047db4,
                            Token, data_10485ed0, data_10486d38, data_10047da4);

extern "C" bool fn_021d7ba4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
