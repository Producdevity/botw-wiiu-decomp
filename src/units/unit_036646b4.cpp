#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03662954(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" unsigned char data_1047be45[];

extern "C" void* fn_0366473c() { return data_1047be45; }

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_10301b84;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10301b84; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03664748(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af3c, data_10495c84, data_10301ba4, Token,
                            data_10486550, data_104927ec, data_10301b94, Token, data_10486548,
                            data_104927e4, data_10301b84);

extern "C" bool fn_03664818(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
