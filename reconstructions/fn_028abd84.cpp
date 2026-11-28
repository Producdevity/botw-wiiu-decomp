#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048dac8;
extern "C" RuntimeTag data_1048dacc;
extern "C" const RuntimeVTable data_10154c18;
extern "C" unsigned data_1048dac0;
extern "C" RuntimeTag data_1048dac4;
extern "C" const RuntimeVTable data_10154c08;
extern "C" unsigned data_10488fc8;
extern "C" RuntimeTag data_1048c144;
extern "C" const RuntimeVTable data_10154bf8;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10154be8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10154bd8;

typedef Pointer<&data_1048dac8, &data_1048dacc, &data_10154c18> Type0;
typedef Pointer<&data_1048dac0, &data_1048dac4, &data_10154c08> Type1;
typedef Pointer<&data_10488fc8, &data_1048c144, &data_10154bf8> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10154be8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10154bd8> Type4;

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

extern "C" bool fn_028abd84(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
