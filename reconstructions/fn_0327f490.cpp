#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbc8, data_10492970, data_1029e9cc,
                            Pointer, data_10486d78, data_10486e2c, data_1029e9bc,
                            Pointer, data_10485ed4, data_10486d3c, data_1029e9ac,
                            Pointer, data_10485ed0, data_10486d38, data_1029e99c);

extern "C" bool fn_0327f490(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
