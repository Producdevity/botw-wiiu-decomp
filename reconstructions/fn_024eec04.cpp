#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b424, data_1048b420, data_100cdd84,
                            Pointer, data_1048b288, data_1048b284, data_100cdd34,
                            Pointer, data_10485ed8, data_10486e88, data_100cdd24,
                            Pointer, data_10485ed0, data_10486d38, data_100cdcac);

extern "C" bool fn_024eec04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
