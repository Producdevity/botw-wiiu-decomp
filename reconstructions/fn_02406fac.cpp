#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aa40, data_1048aa44, data_100ab758,
                            Pointer, data_1048aa38, data_1048aa3c, data_100ab748,
                            Pointer, data_1048aa24, data_1048aa20, data_100ab738,
                            Token, data_10485ed4, data_10486d3c, data_100ab728,
                            Token, data_10485ed0, data_10486d38, data_100ab718);

extern "C" bool fn_02406fac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
