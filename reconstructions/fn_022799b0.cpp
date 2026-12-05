#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489388, data_10489384, data_1006a508,
                            Pointer, data_10489210, data_1048920c, data_1006a4f8,
                            Pointer, data_10487130, data_10487158, data_1006a4e8,
                            Token, data_10485ed4, data_10486d3c, data_1006a4d8,
                            Token, data_10485ed0, data_10486d38, data_1006a4c8);

extern "C" bool fn_022799b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
