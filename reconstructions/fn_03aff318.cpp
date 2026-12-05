#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_1048672c, data_104975f0, data_1036ee80,
                                    Pointer, data_10486780, data_104975f4, data_1036ee90,
                                    Pointer, data_10486774, data_10493ad4, data_1036ede8);

extern "C" bool fn_03aff318(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
