#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c718, data_1048c71c, data_10114870,
                            Pointer, data_1048c710, data_1048c714, data_10114860,
                            Pointer, data_10485ed8, data_10486e88, data_10114850,
                            Pointer, data_10485ed0, data_10486d38, data_10114840);

extern "C" bool fn_026d7d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
