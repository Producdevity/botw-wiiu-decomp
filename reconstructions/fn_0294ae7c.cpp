#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048e114;
extern "C" RuntimeTag data_1048e110;
extern "C" const RuntimeVTable data_1016ce58;
extern "C" unsigned data_1048be28;
extern "C" RuntimeTag data_1048be24;
extern "C" const RuntimeVTable data_1016ce48;
extern "C" unsigned data_1048bc40;
extern "C" RuntimeTag data_1048bc44;
extern "C" const RuntimeVTable data_1016ce38;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1016ce28;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1016ce18;

typedef Pointer<&data_1048e114, &data_1048e110, &data_1016ce58> Type0;
typedef Pointer<&data_1048be28, &data_1048be24, &data_1016ce48> Type1;
typedef Pointer<&data_1048bc40, &data_1048bc44, &data_1016ce38> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1016ce28> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1016ce18> Type4;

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

extern "C" bool fn_0294ae7c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
