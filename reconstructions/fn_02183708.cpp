#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488158, data_1048815c, data_100389e8,
                            Pointer, data_10487654, data_10487658, data_100389d8,
                            Pointer, data_10486d78, data_10486e2c, data_100389c8,
                            Token, data_10485ed4, data_10486d3c, data_100389b8,
                            Token, data_10485ed0, data_10486d38, data_100389a8);

extern "C" bool fn_02183708(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
