#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d9d8, data_1048d9dc, data_10151890,
                            Pointer, data_1048d9c8, data_1048d9cc, data_10151880,
                            Pointer, data_10485ed8, data_10486e88, data_10151870,
                            Pointer, data_10485ed0, data_10486d38, data_10151860);

extern "C" bool fn_02899340(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
