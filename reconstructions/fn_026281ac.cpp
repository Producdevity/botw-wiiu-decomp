#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048c04c;
extern "C" RuntimeTag data_1048c050;
extern "C" const RuntimeVTable data_100fa158;
extern "C" unsigned data_1048bbd8;
extern "C" RuntimeTag data_1048bbdc;
extern "C" const RuntimeVTable data_100fa148;
extern "C" unsigned data_1048b288;
extern "C" RuntimeTag data_1048b284;
extern "C" const RuntimeVTable data_100fa138;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100fa128;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100fa118;

typedef Pointer<&data_1048c04c, &data_1048c050, &data_100fa158> Type0;
typedef Pointer<&data_1048bbd8, &data_1048bbdc, &data_100fa148> Type1;
typedef Pointer<&data_1048b288, &data_1048b284, &data_100fa138> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100fa128> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100fa118> Type4;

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

extern "C" bool fn_026281ac(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
