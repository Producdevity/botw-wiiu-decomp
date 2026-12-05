#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cbc8, data_1048cbcc, data_10125730,
                            Pointer, data_1048cbc0, data_1048cbc4, data_10125720,
                            Pointer, data_10485ed8, data_10486e88, data_10125710,
                            Pointer, data_10485ed0, data_10486d38, data_10125700);

extern "C" bool fn_027599e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
