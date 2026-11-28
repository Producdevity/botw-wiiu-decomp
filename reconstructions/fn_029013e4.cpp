#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048dcbc;
extern "C" RuntimeTag data_1048dcc0;
extern "C" const RuntimeVTable data_1015f828;
extern "C" unsigned data_1048c708;
extern "C" RuntimeTag data_1048c70c;
extern "C" const RuntimeVTable data_1015f818;
extern "C" unsigned data_1048c700;
extern "C" RuntimeTag data_1048c704;
extern "C" const RuntimeVTable data_1015f808;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1015f7f8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1015f7e8;

typedef Pointer<&data_1048dcbc, &data_1048dcc0, &data_1015f828> Type0;
typedef Pointer<&data_1048c708, &data_1048c70c, &data_1015f818> Type1;
typedef Pointer<&data_1048c700, &data_1048c704, &data_1015f808> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1015f7f8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1015f7e8> Type4;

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

extern "C" bool fn_029013e4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
