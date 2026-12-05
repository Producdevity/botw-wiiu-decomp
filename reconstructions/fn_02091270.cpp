#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048717c, data_10487180, data_10011af0,
                            Pointer, data_10486d78, data_10486e2c, data_10011ae0,
                            Pointer, data_10485ed4, data_10486d3c, data_10011ad0,
                            Pointer, data_10485ed0, data_10486d38, data_10011ac0);

extern "C" bool fn_02091270(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
