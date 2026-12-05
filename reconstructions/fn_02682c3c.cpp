#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c464, data_1048c468, data_10108a2c,
                            Pointer, data_1048b590, data_1048b594, data_10108a1c,
                            Pointer, data_10485ed8, data_10486e88, data_10108a0c,
                            Pointer, data_10485ed0, data_10486d38, data_101089fc);

extern "C" bool fn_02682c3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
