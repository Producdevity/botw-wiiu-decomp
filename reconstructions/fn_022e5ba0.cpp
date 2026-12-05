#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048997c, data_10489980, data_10079be4,
                            Pointer, data_10487160, data_1048715c, data_10079bd4,
                            Pointer, data_10487130, data_10487158, data_10079bc4,
                            Token, data_10485ed4, data_10486d3c, data_10079bb4,
                            Token, data_10485ed0, data_10486d38, data_10079ba4);

extern "C" bool fn_022e5ba0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
