#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0362978c(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_03629798(void* p, unsigned char v) { *((unsigned char*)p + 0) = v; }

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_102fd43c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102fd43c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0362e690(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486558, data_10495c48, data_102fd4fc, Token,
                            data_10486550, data_104927ec, data_102fd4ec, Token, data_10486548,
                            data_104927e4, data_102fd43c);

extern "C" bool fn_0362e868(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
