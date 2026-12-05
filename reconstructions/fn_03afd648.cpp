#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10486724, data_10493a70, data_1036ee60,
                                    Pointer, data_10486778, data_10493ad8, data_1036ee90,
                                    Pointer, data_10486774, data_10493ad4, data_1036ede8);

extern "C" bool fn_03afd648(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
