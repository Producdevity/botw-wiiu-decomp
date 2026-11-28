#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a0a4;
extern "C" RuntimeTag data_1048a0a8;
extern "C" const RuntimeVTable data_1008e5c8;
extern "C" unsigned data_10487654;
extern "C" RuntimeTag data_10487658;
extern "C" const RuntimeVTable data_1008e588;
extern "C" unsigned data_10486d78;
extern "C" RuntimeTag data_10486e2c;
extern "C" const RuntimeVTable data_1008e578;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1008e568;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1008e558;

typedef Pointer<&data_1048a0a4, &data_1048a0a8, &data_1008e5c8> Type0;
typedef Pointer<&data_10487654, &data_10487658, &data_1008e588> Type1;
typedef Pointer<&data_10486d78, &data_10486e2c, &data_1008e578> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1008e568> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1008e558> Type4;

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

extern "C" bool fn_0235ccc0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
