#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104893fc, data_104893f8, data_1006b364,
                            Pointer, data_10489210, data_1048920c, data_1006b354,
                            Pointer, data_10487130, data_10487158, data_1006b344,
                            Token, data_10485ed4, data_10486d3c, data_1006b334,
                            Token, data_10485ed0, data_10486d38, data_1006b324);

extern "C" bool fn_0227cc50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
