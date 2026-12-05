#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489080, data_10489084, data_10062a0c,
                            Pointer, data_10489048, data_1048904c, data_100629fc,
                            Pointer, data_10485ed4, data_10486d3c, data_100629ec,
                            Pointer, data_10485ed0, data_10486d38, data_100629dc);

extern "C" bool fn_022542b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
