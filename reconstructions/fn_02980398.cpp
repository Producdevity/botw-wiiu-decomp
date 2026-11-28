#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048e2e8;
extern "C" RuntimeTag data_1048e2ec;
extern "C" const RuntimeVTable data_10173a78;
extern "C" unsigned data_1048b878;
extern "C" RuntimeTag data_1048b87c;
extern "C" const RuntimeVTable data_10173a68;
extern "C" unsigned data_1048b854;
extern "C" RuntimeTag data_1048b850;
extern "C" const RuntimeVTable data_10173a58;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10173a48;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10173a38;

typedef Pointer<&data_1048e2e8, &data_1048e2ec, &data_10173a78> Type0;
typedef Pointer<&data_1048b878, &data_1048b87c, &data_10173a68> Type1;
typedef Pointer<&data_1048b854, &data_1048b850, &data_10173a58> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10173a48> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10173a38> Type4;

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

extern "C" bool fn_02980398(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
