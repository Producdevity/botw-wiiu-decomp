#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a208;
extern "C" RuntimeTag data_1048a20c;
extern "C" const RuntimeVTable data_10092174;
extern "C" unsigned data_1048a1f8;
extern "C" RuntimeTag data_1048a1fc;
extern "C" const RuntimeVTable data_10092164;
extern "C" unsigned data_1048a1f0;
extern "C" RuntimeTag data_1048a1f4;
extern "C" const RuntimeVTable data_10092154;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10092134;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10092124;

typedef Pointer<&data_1048a208, &data_1048a20c, &data_10092174> Type0;
typedef Pointer<&data_1048a1f8, &data_1048a1fc, &data_10092164> Type1;
typedef Pointer<&data_1048a1f0, &data_1048a1f4, &data_10092154> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10092134> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10092124> Type4;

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

extern "C" bool fn_0237182c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
