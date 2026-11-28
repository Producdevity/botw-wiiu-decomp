#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10488e64;
extern "C" RuntimeTag data_10488e68;
extern "C" const RuntimeVTable data_1005b0e8;
extern "C" unsigned data_10488804;
extern "C" RuntimeTag data_10488808;
extern "C" const RuntimeVTable data_1005b0d8;
extern "C" unsigned data_10487e58;
extern "C" RuntimeTag data_10487e5c;
extern "C" const RuntimeVTable data_1005b0c8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1005b0b8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1005b0a8;

typedef Pointer<&data_10488e64, &data_10488e68, &data_1005b0e8> Type0;
typedef Pointer<&data_10488804, &data_10488808, &data_1005b0d8> Type1;
typedef Pointer<&data_10487e58, &data_10487e5c, &data_1005b0c8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1005b0b8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1005b0a8> Type4;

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

extern "C" bool fn_02226c64(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
