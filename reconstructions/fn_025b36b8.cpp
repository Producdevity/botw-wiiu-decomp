#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bcf8, data_1048bcfc, data_100eb998,
                            Pointer, data_1048bcf0, data_1048bcf4, data_100eb988,
                            Pointer, data_10485ed8, data_10486e88, data_100eb978,
                            Pointer, data_10485ed0, data_10486d38, data_100eb968);

extern "C" bool fn_025b36b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
