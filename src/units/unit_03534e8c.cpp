#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_035349ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03534a84(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03534a8c(void* p) { return false; }

extern "C" bool fn_03534a94(void* p) { return false; }

extern "C" bool fn_03534b38(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" bool fn_03534d90(void* object) { return (*(int*)((char*)object + 308)) != 0; }

extern "C" void fn_03534da0(void);

extern "C" void fn_03571f68(void*, int);

extern "C" char* data_1047c390;

extern "C" int data_104722a8;

namespace {
struct Child {
    char unknown_0[0x70];
    int value;
};
struct Manager {
    char unknown_0[0x28];
    Child* child;
};
} // namespace

extern "C" void fn_03534dfc(void) {
    fn_03534da0();
    fn_03571f68((void*)(data_104722a8 + 0x180), 1);
    if (data_1047c390 != 0) {
        Child* child = ((Manager*)data_1047c390)->child;
        if (child != 0) {
            child->value = 0;
        }
    }
}

extern "C" const unsigned char data_102d9e90[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03534fd4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d9e90;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ee1c, data_10494250, data_102d9d90, Token,
                            data_10486c80, data_104912b4, data_102d9d80, Token, data_10486c7c,
                            data_104912b0, data_102d9d60);

extern "C" bool fn_03535034(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d9d60;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d9d60; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_035351a0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
