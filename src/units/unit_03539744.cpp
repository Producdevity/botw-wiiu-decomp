#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03538f64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0353903c(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03539044(void* p) { return false; }

extern "C" bool fn_0353904c(void* p) { return false; }

extern "C" bool fn_035390f0(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" const unsigned char data_102daea0[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03539868(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102daea0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1e8, data_10494234, data_102dada0, Token,
                            data_10486c80, data_104912b4, data_102dad90, Token, data_10486c7c,
                            data_104912b0, data_102dad70);

extern "C" bool fn_035398c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102dad70;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102dad70; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03539a34(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
