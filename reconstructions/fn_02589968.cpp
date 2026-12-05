#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bb90, data_1048bb94, data_100e614c,
                            Pointer, data_1048bb78, data_1048bb7c, data_100e613c,
                            Pointer, data_10485ed8, data_10486e88, data_100e612c,
                            Pointer, data_10485ed0, data_10486d38, data_100e611c);

extern "C" bool fn_02589968(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
