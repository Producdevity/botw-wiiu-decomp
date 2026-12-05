#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d608, data_1048d60c, data_101446b8,
                            Pointer, data_1048c368, data_1048c36c, data_101446a8,
                            Pointer, data_10486e8c, data_10486e90, data_10144698,
                            Token, data_10485ed8, data_10486e88, data_10144688,
                            Token, data_10485ed0, data_10486d38, data_10144678);

extern "C" bool fn_02848a9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
