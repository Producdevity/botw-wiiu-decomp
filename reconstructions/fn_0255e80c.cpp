#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b940, data_1048b944, data_100df080,
                            Pointer, data_1048b520, data_1048b524, data_100df070,
                            Pointer, data_10485ed8, data_10486e88, data_100df060,
                            Pointer, data_10485ed0, data_10486d38, data_100df050);

extern "C" bool fn_0255e80c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
