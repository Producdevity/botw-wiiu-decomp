#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489e94, data_10489e98, data_10086ea0,
                            Pointer, data_10489e44, data_10489e40, data_10086e90,
                            Pointer, data_104881d4, data_104881d0, data_10086e80,
                            Token, data_10485ed4, data_10486d3c, data_10086e70,
                            Token, data_10485ed0, data_10486d38, data_10086e60);

extern "C" bool fn_0233053c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
