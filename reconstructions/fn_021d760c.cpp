#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104886a4;
extern "C" RuntimeTag data_104886a8;
extern "C" const RuntimeVTable data_10047abc;
extern "C" unsigned data_1048869c;
extern "C" RuntimeTag data_104886a0;
extern "C" const RuntimeVTable data_10047aac;
extern "C" unsigned data_10488680;
extern "C" RuntimeTag data_1048867c;
extern "C" const RuntimeVTable data_10047a9c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10047a8c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10047a7c;

typedef Pointer<&data_104886a4, &data_104886a8, &data_10047abc> Type0;
typedef Pointer<&data_1048869c, &data_104886a0, &data_10047aac> Type1;
typedef Pointer<&data_10488680, &data_1048867c, &data_10047a9c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10047a8c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10047a7c> Type4;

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

extern "C" bool fn_021d760c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
