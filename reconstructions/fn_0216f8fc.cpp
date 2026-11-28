#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10487fdc;
extern "C" RuntimeTag data_10487fe0;
extern "C" const RuntimeVTable data_10034a78;
extern "C" unsigned data_10487fd4;
extern "C" RuntimeTag data_10487fd8;
extern "C" const RuntimeVTable data_10034a68;
extern "C" unsigned data_10487fcc;
extern "C" RuntimeTag data_10487fd0;
extern "C" const RuntimeVTable data_10034a58;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10034a48;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10034a38;

typedef Pointer<&data_10487fdc, &data_10487fe0, &data_10034a78> Type0;
typedef Pointer<&data_10487fd4, &data_10487fd8, &data_10034a68> Type1;
typedef Pointer<&data_10487fcc, &data_10487fd0, &data_10034a58> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10034a48> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10034a38> Type4;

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

extern "C" bool fn_0216f8fc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
