#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a45c;
extern "C" RuntimeTag data_1048a460;
extern "C" const RuntimeVTable data_100995b4;
extern "C" unsigned data_1048a454;
extern "C" RuntimeTag data_1048a458;
extern "C" const RuntimeVTable data_1009958c;
extern "C" unsigned data_1048a41c;
extern "C" RuntimeTag data_1048a420;
extern "C" const RuntimeVTable data_1009957c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1009956c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1009955c;

typedef Pointer<&data_1048a45c, &data_1048a460, &data_100995b4> Type0;
typedef Pointer<&data_1048a454, &data_1048a458, &data_1009958c> Type1;
typedef Pointer<&data_1048a41c, &data_1048a420, &data_1009957c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1009956c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1009955c> Type4;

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

extern "C" bool fn_0239d238(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
