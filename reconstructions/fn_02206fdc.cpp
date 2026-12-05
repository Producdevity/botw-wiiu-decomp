#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488ae8, data_10488aec, data_10052e14,
                            Pointer, data_10487920, data_1048791c, data_10052e04,
                            Pointer, data_10485ed4, data_10486d3c, data_10052df4,
                            Pointer, data_10485ed0, data_10486d38, data_10052de4);

extern "C" bool fn_02206fdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
