#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048739c, data_104873a0, data_1008ade0,
                            Pointer, data_10487388, data_10487384, data_1008add0,
                            Pointer, data_10487130, data_10487158, data_1008adc0,
                            Token, data_10485ed4, data_10486d3c, data_1008adb0,
                            Token, data_10485ed0, data_10486d38, data_1008ada0);

extern "C" bool fn_02345744(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
