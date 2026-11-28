#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104866b0;
extern "C" RuntimeTag data_10491fe0;
extern "C" const RuntimeVTable data_1022a544;
extern "C" unsigned data_104866a8;
extern "C" RuntimeTag data_10491fdc;
extern "C" const RuntimeVTable data_1022a524;
extern "C" unsigned data_10485f08;
extern "C" RuntimeTag data_1048b0d8;
extern "C" const RuntimeVTable data_1022a514;
extern "C" unsigned data_10485eec;
extern "C" RuntimeTag data_104868ec;
extern "C" const RuntimeVTable data_1022a504;
extern "C" unsigned data_10485ee8;
extern "C" RuntimeTag data_10486a8c;
extern "C" const RuntimeVTable data_1022a4f4;

typedef Pointer<&data_104866b0, &data_10491fe0, &data_1022a544> Type0;
typedef Pointer<&data_104866a8, &data_10491fdc, &data_1022a524> Type1;
typedef Pointer<&data_10485f08, &data_1048b0d8, &data_1022a514> Type2;
typedef Token<&data_10485eec, &data_104868ec, &data_1022a504> Type3;
typedef Token<&data_10485ee8, &data_10486a8c, &data_1022a4f4> Type4;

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

extern "C" bool fn_02f38060(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
