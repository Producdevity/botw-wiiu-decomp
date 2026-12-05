#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489e08, data_10489e0c, data_10085e54,
                            Token, data_10485ed4, data_10486d3c, data_10085e44,
                            Token, data_10485ed0, data_10486d38, data_10085e34);

extern "C" bool fn_02321c14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
