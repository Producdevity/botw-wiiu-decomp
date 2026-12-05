#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048e224, data_1048e228, data_101705a4,
                            Pointer, data_1048e21c, data_1048e220, data_10170594,
                            Pointer, data_1048e214, data_1048e218, data_10170584,
                            Token, data_10485ed8, data_10486e88, data_10170574,
                            Token, data_10485ed0, data_10486d38, data_10170564);

extern "C" bool fn_0296c890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
