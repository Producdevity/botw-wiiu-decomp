#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a268, data_1048a26c, data_1009354c,
                            Pointer, data_104880c0, data_104880c4, data_1009353c,
                            Pointer, data_10485ed4, data_10486d3c, data_1009352c,
                            Pointer, data_10485ed0, data_10486d38, data_1009351c);

extern "C" bool fn_0237acb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
