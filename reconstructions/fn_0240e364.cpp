#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aa98, data_1048aa94, data_100aca94,
                            Pointer, data_1048aa8c, data_1048aa90, data_100aca84,
                            Pointer, data_1048aa84, data_1048aa88, data_100aca74,
                            Token, data_10485ed4, data_10486d3c, data_100aca64,
                            Token, data_10485ed0, data_10486d38, data_100aca54);

extern "C" bool fn_0240e364(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
