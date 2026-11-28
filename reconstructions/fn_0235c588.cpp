#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a09c;
extern "C" RuntimeTag data_1048a0a0;
extern "C" const RuntimeVTable data_1008e3d4;
extern "C" unsigned data_1048a094;
extern "C" RuntimeTag data_1048a098;
extern "C" const RuntimeVTable data_1008e3c4;
extern "C" unsigned data_10487fcc;
extern "C" RuntimeTag data_10487fd0;
extern "C" const RuntimeVTable data_1008e3b4;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1008e3a4;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1008e394;

typedef Pointer<&data_1048a09c, &data_1048a0a0, &data_1008e3d4> Type0;
typedef Pointer<&data_1048a094, &data_1048a098, &data_1008e3c4> Type1;
typedef Pointer<&data_10487fcc, &data_10487fd0, &data_1008e3b4> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1008e3a4> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1008e394> Type4;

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

extern "C" bool fn_0235c588(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
