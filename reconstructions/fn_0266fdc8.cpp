#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c304, data_1048c308, data_10105380,
                            Pointer, data_1048c1b0, data_1048c1b4, data_10105370,
                            Pointer, data_10485ed8, data_10486e88, data_10105360,
                            Pointer, data_10485ed0, data_10486d38, data_10105350);

extern "C" bool fn_0266fdc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
