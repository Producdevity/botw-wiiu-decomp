#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e368, data_1048e36c, data_10175d88,
                            Pointer, data_1048c928, data_1048c92c, data_10175d78,
                            Pointer, data_10485ed8, data_10486e88, data_10175d68,
                            Pointer, data_10485ed0, data_10486d38, data_10175d58);

extern "C" bool fn_029943fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
