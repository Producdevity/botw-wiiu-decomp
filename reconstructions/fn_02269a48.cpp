#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048921c, data_10489220, data_10066e24,
                            Pointer, data_10487160, data_1048715c, data_10066e14,
                            Pointer, data_10487130, data_10487158, data_10066e04,
                            Token, data_10485ed4, data_10486d3c, data_10066df4,
                            Token, data_10485ed0, data_10486d38, data_10066de4);

extern "C" bool fn_02269a48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
