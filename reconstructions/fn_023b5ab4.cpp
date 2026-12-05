#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a61c, data_1048a620, data_1009e71c,
                            Pointer, data_10487130, data_10487158, data_1009e70c,
                            Pointer, data_10485ed4, data_10486d3c, data_1009e6fc,
                            Pointer, data_10485ed0, data_10486d38, data_1009e6ec);

extern "C" bool fn_023b5ab4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
