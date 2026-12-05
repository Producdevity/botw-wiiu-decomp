#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490bec, data_10492658, data_1032063c,
                            Pointer, data_10486f8c, data_1049265c, data_1032062c,
                            Pointer, data_104867c8, data_1049160c, data_1032061c,
                            Token, data_10485eec, data_104868ec, data_1032060c,
                            Token, data_10485ee8, data_10486a8c, data_103205fc);

extern "C" bool fn_037fc1e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
