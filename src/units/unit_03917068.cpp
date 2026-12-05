#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" const float data_1059527c;

extern "C" float fn_0391162c(void* p) { return data_1059527c; }

extern "C" int fn_03911638(void* p) { return 9; }

extern "C" void fn_03911980(void*);

extern "C" void fn_03911a04(void* object) {
    unsigned int flags = *(unsigned char*)object;
    flags &= ~1;
    *(unsigned char*)object = flags;
    fn_03911980(object);
}

extern "C" float data_10338eac;

extern "C" float fn_03913454(float x) { return x / data_10338eac; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104927f4, data_104927f0, data_10338dc4, Token,
                            data_10486550, data_104927ec, data_10338db4, Token, data_10486548,
                            data_104927e4, data_10338da4);

extern "C" bool fn_039172e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_10338da4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10338da4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03917470(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
