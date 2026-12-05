#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bc0, data_10489bc4, data_1007f574,
                            Pointer, data_10489128, data_1048912c, data_1007f564,
                            Pointer, data_10487130, data_10487158, data_1007f554,
                            Token, data_10485ed4, data_10486d3c, data_1007f544,
                            Token, data_10485ed0, data_10486d38, data_1007f534);

extern "C" bool fn_023056fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
