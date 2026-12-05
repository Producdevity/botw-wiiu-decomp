#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c78c, data_1048c790, data_101168b0,
                            Pointer, data_1048b490, data_1048b494, data_10116890,
                            Pointer, data_10485ed8, data_10486e88, data_10116880,
                            Pointer, data_10485ed0, data_10486d38, data_10116870);

extern "C" bool fn_026e3e80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
