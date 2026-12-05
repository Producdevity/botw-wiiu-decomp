#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c758, data_1048c75c, data_10115b18,
                            Pointer, data_1048b30c, data_1048b310, data_10115b08,
                            Pointer, data_1048b304, data_1048b308, data_10115af8,
                            Token, data_10485ed8, data_10486e88, data_10115ae8,
                            Token, data_10485ed0, data_10486d38, data_10115ad8);

extern "C" bool fn_026de124(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
