#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489be0, data_10489be4, data_1007fbb4,
                            Pointer, data_1048775c, data_10487758, data_1007fba4,
                            Pointer, data_10485ed4, data_10486d3c, data_1007fb94,
                            Pointer, data_10485ed0, data_10486d38, data_1007fb84);

extern "C" bool fn_023062bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
