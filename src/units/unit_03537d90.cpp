#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_035373a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03537478(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03537480(void* p) { return false; }

extern "C" bool fn_03537488(void* p) { return false; }

extern "C" bool fn_0353752c(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" bool fn_0353753c(void* p) { return *(int*)((char*)p + 312) == 2; }

extern "C" const unsigned char data_102da8b0[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03537ea0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102da8b0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10492d7c, data_10494230, data_102da770, Token,
                            data_10486c80, data_104912b4, data_102da760, Token, data_10486c7c,
                            data_104912b0, data_102da740);

extern "C" bool fn_03537f00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102da740;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102da740; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03538068(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
