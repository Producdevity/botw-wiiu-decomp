#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104916d0;
extern "C" RuntimeTag data_104916cc;
extern "C" const RuntimeVTable data_10237e6c;
extern "C" unsigned data_10486708;
extern "C" RuntimeTag data_10486fec;
extern "C" const RuntimeVTable data_10237e2c;
extern "C" unsigned data_10486700;
extern "C" RuntimeTag data_10486f80;
extern "C" const RuntimeVTable data_10237e1c;
extern "C" unsigned data_104866fc;
extern "C" RuntimeTag data_10486f7c;
extern "C" const RuntimeVTable data_10237e0c;
extern "C" unsigned data_104866f8;
extern "C" RuntimeTag data_10486f78;
extern "C" const RuntimeVTable data_10237cfc;

typedef Pointer<&data_104916d0, &data_104916cc, &data_10237e6c> Type0;
typedef Pointer<&data_10486708, &data_10486fec, &data_10237e2c> Type1;
typedef Pointer<&data_10486700, &data_10486f80, &data_10237e1c> Type2;
typedef Token<&data_104866fc, &data_10486f7c, &data_10237e0c> Type3;
typedef Token<&data_104866f8, &data_10486f78, &data_10237cfc> Type4;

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

extern "C" bool fn_02f933e4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
