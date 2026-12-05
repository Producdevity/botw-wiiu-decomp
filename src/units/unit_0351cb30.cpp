#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_0351c2b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_035486b0, 0, 0>(object, release_flags);
}

extern "C" bool fn_0351c314(void* p) { return false; }

extern "C" bool fn_0351c320(void* p) { return false; }

extern "C" bool fn_0351c32c(void* p) { return false; }

typedef int s32;

typedef float f32;

extern "C" void fn_0351c5fc(void*, float);

extern "C" void fn_0351c668(void*);

extern "C" void fn_03571f68(void*, int);

extern "C" f32 data_102d60c0;

extern "C" s32 data_104722a8;

extern "C" void fn_0351c690(void* object) {
    fn_0351c5fc(object, data_102d60c0);
    fn_03571f68((void*)(data_104722a8 + 0x180), 1);
    fn_0351c668(object);
}

extern "C" bool fn_0351ca08(void* object) { return (*(int*)((char*)object + 308)) != 0; }

extern "C" f32 data_102d60d0;

extern "C" void fn_0351ca18(void* object) {
    fn_0351c5fc(object, data_102d60d0);
    fn_03571f68((void*)(data_104722a8 + 0x180), 0);
    fn_0351c668(object);
}

extern "C" const unsigned char data_102d602c[];

extern "C" void fn_0351cc60(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d602c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c90c, data_1049424c, data_102d5edc, Token,
                            data_10486c80, data_104912b4, data_102d5ecc, Token, data_10486c7c,
                            data_104912b0, data_102d5eac);

extern "C" bool fn_0351ccc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d5eac;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d5eac; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0351ce28(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
