#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_0396ab88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03969784(void*, void*, void*, void*);

extern "C" s32 data_103461c8;

extern "C" s32** fn_0396abdc(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_103461c8;
    }
    return result;
}

extern "C" const float data_103461c4;

extern "C" float fn_0396aca4(void* p) { return data_103461c4; }

extern "C" int fn_0396acb4(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487440, data_1049739c, data_103461b4, Pointer,
                            data_10487408, data_10497368, data_103461a4, Pointer, data_10487404,
                            data_1049667c, data_10346194, Token, data_104873f8, data_10495dd4,
                            data_10346184, Token, data_10486300, data_10495dac, data_10346174);

extern "C" bool fn_0396acc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0396ae08(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0396aed8(const unsigned* value) { return *value; }

extern "C" unsigned fn_0396af74(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03485a50(void*, void*);

extern "C" bool fn_03485c18(const void*);

extern "C" void fn_034868c0(void*, void*);

extern "C" s32 data_10346370;

extern "C" s32 data_103463e8;

namespace {
struct TwoTableTarget {
    char unknown_0[0xC];
    s32* first_table;
    s32* second_table;
};

inline TwoTableTarget* fields(void* object) { return reinterpret_cast<TwoTableTarget*>(object); }
} // namespace

extern "C" void fn_0396b1cc(void* object, s32 flags) {
    if (object != 0) {
        fields(object)->first_table = &data_10346370;
        fields(object)->second_table = &data_103463e8;
        if (fn_03485c18(object) != 0) {
            fn_034868c0(object, 0);
        }
        fn_03485a50(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_10485e94;

extern "C" RuntimeTag data_10486bf8;

extern "C" const RuntimeVTable data_10346328;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10346328; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486bf8;
    if (data_10485e94 == 0) {
        data_10485e94 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0396b49c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
