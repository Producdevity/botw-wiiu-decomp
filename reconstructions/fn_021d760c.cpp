#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104886a4, data_104886a8, data_10047abc,
                            Pointer, data_1048869c, data_104886a0, data_10047aac,
                            Pointer, data_10488680, data_1048867c, data_10047a9c,
                            Token, data_10485ed4, data_10486d3c, data_10047a8c,
                            Token, data_10485ed0, data_10486d38, data_10047a7c);

extern "C" bool fn_021d760c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
