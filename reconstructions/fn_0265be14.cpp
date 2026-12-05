#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c268, data_1048c26c, data_10102590,
                            Pointer, data_1048b490, data_1048b494, data_10102570,
                            Pointer, data_10485ed8, data_10486e88, data_10102560,
                            Pointer, data_10485ed0, data_10486d38, data_10102550);

extern "C" bool fn_0265be14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
