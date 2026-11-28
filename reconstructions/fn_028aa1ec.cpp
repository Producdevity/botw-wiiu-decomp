#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048dab0;
extern "C" RuntimeTag data_1048dab4;
extern "C" const RuntimeVTable data_1015470c;
extern "C" unsigned data_1048daa8;
extern "C" RuntimeTag data_1048daac;
extern "C" const RuntimeVTable data_101546fc;
extern "C" unsigned data_1048daa0;
extern "C" RuntimeTag data_1048daa4;
extern "C" const RuntimeVTable data_1015469c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1015468c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1015467c;

typedef Pointer<&data_1048dab0, &data_1048dab4, &data_1015470c> Type0;
typedef Pointer<&data_1048daa8, &data_1048daac, &data_101546fc> Type1;
typedef Pointer<&data_1048daa0, &data_1048daa4, &data_1015469c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1015468c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1015467c> Type4;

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

extern "C" bool fn_028aa1ec(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
