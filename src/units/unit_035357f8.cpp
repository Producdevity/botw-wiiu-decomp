#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_035351dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035352b4(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_035352bc(void* p) { return false; }

extern "C" bool fn_035352c4(void* p) { return false; }

extern "C" bool fn_03535368(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" const char data_10555fc0;

extern "C" const float data_102da27c;

extern "C" void* fn_0354ed84(void* owner, const void* name);

extern "C" void* fn_03510f04(void* object, void* owner);

extern "C" void fn_03bb60c8(void* target, float first, float second);

extern "C" void fn_035353b0(void* p) {
    char* self = (char*)p;
    void* object = fn_0354ed84(self + 12, &data_10555fc0);
    *(void**)(self + 352) = object;
    if (object && fn_03510f04(object, self + 12)) {
        float second = *(float*)(*(char**)((char*)p + 308) + 444);
        fn_03bb60c8((char*)p + 316, data_102da27c, second);
    }
}

extern "C" void fn_035357ec(void* p, const void* q) {
    *(unsigned*)((char*)p + 356) = *(const unsigned*)((const char*)q + 0);
}

extern "C" const unsigned char data_102da1f4[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03535944(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102da1f4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10494070, data_10494218, data_102da08c, Token,
                            data_10486c80, data_104912b4, data_102da07c, Token, data_10486c7c,
                            data_104912b0, data_102da05c);

extern "C" bool fn_035359a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102da05c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102da05c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03535ce0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
