#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487e70, data_1049298c, data_102a1260,
                            Pointer, data_10486e3c, data_10487328, data_102a1250,
                            Pointer, data_10485cd8, data_10485cdc, data_102a1240,
                            Pointer, data_10485cd0, data_10485cd4, data_102a1230);

extern "C" bool fn_032887fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
