#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bdac, data_1048bdb0, data_100eedd4,
                            Pointer, data_1048bda4, data_1048bda8, data_100eedb4,
                            Pointer, data_10485ed8, data_10486e88, data_100eeda4,
                            Pointer, data_10485ed0, data_10486d38, data_100eed94);

extern "C" bool fn_025d14e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
