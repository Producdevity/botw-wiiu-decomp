#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104895cc;
extern "C" RuntimeTag data_104895c8;
extern "C" const RuntimeVTable data_1008a654;
extern "C" unsigned data_10487928;
extern "C" RuntimeTag data_10487924;
extern "C" const RuntimeVTable data_1008a644;
extern "C" unsigned data_10487920;
extern "C" RuntimeTag data_1048791c;
extern "C" const RuntimeVTable data_1008a634;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1008a624;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1008a614;

typedef Pointer<&data_104895cc, &data_104895c8, &data_1008a654> Type0;
typedef Pointer<&data_10487928, &data_10487924, &data_1008a644> Type1;
typedef Pointer<&data_10487920, &data_1048791c, &data_1008a634> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1008a624> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1008a614> Type4;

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

extern "C" bool fn_02344080(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
