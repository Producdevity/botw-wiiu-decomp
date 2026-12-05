#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c1d4, data_1048c1d8, data_10100320,
                            Pointer, data_1048c1cc, data_1048c1d0, data_10100310,
                            Pointer, data_10485ed8, data_10486e88, data_10100300,
                            Pointer, data_10485ed0, data_10486d38, data_101002f0);

extern "C" bool fn_026511d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
