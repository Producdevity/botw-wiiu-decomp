#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bd8, data_10489bdc, data_1007fa2c,
                            Pointer, data_10489128, data_1048912c, data_1007fa1c,
                            Pointer, data_10487130, data_10487158, data_1007fa0c,
                            Token, data_10485ed4, data_10486d3c, data_1007f9fc,
                            Token, data_10485ed0, data_10486d38, data_1007f9ec);

extern "C" bool fn_02305ff0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
