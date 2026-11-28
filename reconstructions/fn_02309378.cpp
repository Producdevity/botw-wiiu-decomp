#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104892d0;
extern "C" RuntimeTag data_104892d4;
extern "C" const RuntimeVTable data_100808d8;
extern "C" unsigned data_10489128;
extern "C" RuntimeTag data_1048912c;
extern "C" const RuntimeVTable data_100808c8;
extern "C" unsigned data_10487130;
extern "C" RuntimeTag data_10487158;
extern "C" const RuntimeVTable data_100808b8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100808a8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10080898;

typedef Pointer<&data_104892d0, &data_104892d4, &data_100808d8> Type0;
typedef Pointer<&data_10489128, &data_1048912c, &data_100808c8> Type1;
typedef Pointer<&data_10487130, &data_10487158, &data_100808b8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100808a8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10080898> Type4;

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

extern "C" bool fn_02309378(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
