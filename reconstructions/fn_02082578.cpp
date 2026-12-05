#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487048, data_10487044, data_1000f360,
                            Pointer, data_10487040, data_1048703c, data_1000f350,
                            Pointer, data_10487038, data_10487034, data_1000f340,
                            Token, data_10485ed4, data_10486d3c, data_1000f330,
                            Token, data_10485ed0, data_10486d38, data_1000f320);

extern "C" bool fn_02082578(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
