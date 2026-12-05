#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b788, data_1048b78c, data_1011991c,
                            Pointer, data_1048b5e0, data_1048b5e4, data_101198fc,
                            Pointer, data_10485ed8, data_10486e88, data_101198ec,
                            Pointer, data_10485ed0, data_10486d38, data_101198dc);

extern "C" bool fn_026fabc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
