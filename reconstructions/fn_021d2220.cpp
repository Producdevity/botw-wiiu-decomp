#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488634, data_10488638, data_100466d8,
                            Pointer, data_10487388, data_10487384, data_100466c8,
                            Pointer, data_10487130, data_10487158, data_100466b8,
                            Token, data_10485ed4, data_10486d3c, data_100466a8,
                            Token, data_10485ed0, data_10486d38, data_10046698);

extern "C" bool fn_021d2220(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
