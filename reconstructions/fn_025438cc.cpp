#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b820, data_1048b824, data_100dac64,
                            Pointer, data_1048b214, data_1048b218, data_100dac54,
                            Pointer, data_10485ed8, data_10486e88, data_100dac44,
                            Pointer, data_10485ed0, data_10486d38, data_100dac34);

extern "C" bool fn_025438cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
