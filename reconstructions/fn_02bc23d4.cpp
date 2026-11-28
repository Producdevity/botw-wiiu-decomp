#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048fc58;
extern "C" RuntimeTag data_104905bc;
extern "C" const RuntimeVTable data_101b7ee8;
extern "C" unsigned data_1048fbf8;
extern "C" RuntimeTag data_10490558;
extern "C" const RuntimeVTable data_101b7ed8;
extern "C" unsigned data_1048fbdc;
extern "C" RuntimeTag data_10490534;
extern "C" const RuntimeVTable data_101b7ec8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_101b7eb8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_101b7ea8;

typedef Pointer<&data_1048fc58, &data_104905bc, &data_101b7ee8> Type0;
typedef Pointer<&data_1048fbf8, &data_10490558, &data_101b7ed8> Type1;
typedef Pointer<&data_1048fbdc, &data_10490534, &data_101b7ec8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_101b7eb8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_101b7ea8> Type4;

static inline int level4(const RuntimeTag* other) {
    return other == &Type4::get();
}

static inline unsigned level3(const RuntimeTag* other) {
    if (other == &Type3::get())
        return 1u;
    return level4(other);
}

static inline bool level2(const RuntimeTag* other) {
    const RuntimeTag* cls = Type2::get();
    if (other == cls)
        return true;
    return level3(other);
}

static inline unsigned level1(const RuntimeTag* other) {
    unsigned result = other == Type1::get() ? 1u : level2(other);
    return result & 0xffu;
}

extern "C" bool fn_02bc23d4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
