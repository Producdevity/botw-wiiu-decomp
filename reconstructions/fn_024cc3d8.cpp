#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b258;
extern "C" RuntimeTag data_1048b254;
extern "C" const RuntimeVTable data_100c8f68;
extern "C" unsigned data_1048b250;
extern "C" RuntimeTag data_1048b24c;
extern "C" const RuntimeVTable data_100c8f58;
extern "C" unsigned data_1048b248;
extern "C" RuntimeTag data_1048b244;
extern "C" const RuntimeVTable data_100c8f48;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100c8f38;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100c8f28;

typedef Pointer<&data_1048b258, &data_1048b254, &data_100c8f68> Type0;
typedef Pointer<&data_1048b250, &data_1048b24c, &data_100c8f58> Type1;
typedef Pointer<&data_1048b248, &data_1048b244, &data_100c8f48> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100c8f38> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100c8f28> Type4;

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

extern "C" bool fn_024cc3d8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
