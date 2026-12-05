#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489d30, data_10489d34, data_10083ce8,
                            Token, data_10485ed4, data_10486d3c, data_10083cd8,
                            Token, data_10485ed0, data_10486d38, data_10083cc8);

extern "C" bool fn_02317cd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
