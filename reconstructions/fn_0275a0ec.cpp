#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048cbd8;
extern "C" RuntimeTag data_1048cbdc;
extern "C" const RuntimeVTable data_10125960;
extern "C" unsigned data_1048cbc8;
extern "C" RuntimeTag data_1048cbcc;
extern "C" const RuntimeVTable data_10125950;
extern "C" unsigned data_1048cbc0;
extern "C" RuntimeTag data_1048cbc4;
extern "C" const RuntimeVTable data_10125940;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10125930;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10125920;

typedef Pointer<&data_1048cbd8, &data_1048cbdc, &data_10125960> Type0;
typedef Pointer<&data_1048cbc8, &data_1048cbcc, &data_10125950> Type1;
typedef Pointer<&data_1048cbc0, &data_1048cbc4, &data_10125940> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10125930> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10125920> Type4;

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

extern "C" bool fn_0275a0ec(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
