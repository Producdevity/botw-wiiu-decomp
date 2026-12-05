#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048902c, data_10489030, data_10061dfc,
                            Pointer, data_10489024, data_10489028, data_10061dec,
                            Pointer, data_10485ed4, data_10486d3c, data_10061db4,
                            Pointer, data_10485ed0, data_10486d38, data_10061da4);

extern "C" bool fn_02252100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
