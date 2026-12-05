#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488e7c, data_10488e80, data_1005ba18,
                            Pointer, data_10488978, data_1048897c, data_1005ba08,
                            Pointer, data_10485ed4, data_10486d3c, data_1005b9f8,
                            Pointer, data_10485ed0, data_10486d38, data_1005b9e8);

extern "C" bool fn_02228ea4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
