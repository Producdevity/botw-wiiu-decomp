#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486e40, data_1048766c, data_1029fd58,
                            Pointer, data_10486e3c, data_10487328, data_1029fd48,
                            Pointer, data_10485cd8, data_10485cdc, data_1029fd38,
                            Pointer, data_10485cd0, data_10485cd4, data_1029fd28);

extern "C" bool fn_03282954(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
