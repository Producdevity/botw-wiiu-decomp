#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489e28, data_10489e2c, data_10086748,
                            Token, data_10485ed4, data_10486d3c, data_10086658,
                            Token, data_10485ed0, data_10486d38, data_10086648);

extern "C" bool fn_0232beec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
