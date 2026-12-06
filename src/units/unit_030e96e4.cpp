#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"
#include "botw/proc_accessor.h"
#include "botw/ghs_intrinsics.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104863f8, data_1049250c, data_1027c768, Token,
                            data_10486218, data_1048b624, data_1027c758, Token, data_10486204,
                            data_1048b620, data_1027c748);

extern "C" bool fn_030d880c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char fn_030d88c8(void* p) { return *((unsigned char*)p + 352); }

extern "C" unsigned char fn_030d8f7c(void* p) { return *((unsigned char*)p + 348); }

extern "C" unsigned char fn_030d9ce0(void* p) { return *((unsigned char*)p + 355); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030beae0(void*, const void*);

extern "C" unsigned char data_1027c984[];

extern "C" void* fn_030d9ce8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_030beae0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1027c984;
    return storage;
}

extern "C" void fn_0434a728(int, int);

extern "C" void fn_030d9d4c(void* object) {
    fn_0434a728(*(int*)(*(char**)((char*)object + 12) + 348), 1);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0434c000(void* dst, int value, unsigned size);

namespace {
struct ZeroedTailTarget {
    char unknown_0[0xAC0];
    int value_ac0;
    int value_ac4;
};
} // namespace

extern "C" void* fn_030d9e28(void* self) {
    if (self != 0 || (self = fn_0308e578(0xAC8)) != 0) {
        static_cast<ZeroedTailTarget*>(self)->value_ac0 = 0;
        static_cast<ZeroedTailTarget*>(self)->value_ac4 = -2;
        fn_0434c000(self, 0, 0xAC0);
    }
    return self;
}

extern "C" void fn_030dac10(void* p) { *((unsigned char*)p + 504) = 1; }

extern "C" unsigned data_104861f8;

extern "C" RuntimeTag data_10490b20;

extern "C" const RuntimeVTable data_1027cb8c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027cb8c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490b20;
    if (data_104861f8 == 0) {
        data_104861f8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030db888(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_030db92c(void* p) { return false; }

extern "C" void fn_030dbabc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030dcd2c(void* self, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e,
                            unsigned f, unsigned g, unsigned h);

extern "C" void fn_030dce44(void* self, unsigned, unsigned a, unsigned b, unsigned c) {
    fn_030dcd2c(self, a, b, c, *(unsigned*)((char*)self + 212), 4, *(unsigned*)((char*)self + 216),
                6, 0);
}

extern "C" void fn_030dcf84(void* self, unsigned, unsigned a, unsigned b, unsigned c) {
    fn_030dcd2c(self, a, b, c, *(unsigned*)((char*)self + 248), 34, *(unsigned*)((char*)self + 252),
                192, 0);
}

extern "C" void fn_030dcfc8(void* self, unsigned, unsigned a, unsigned b, unsigned c) {
    fn_030dcd2c(self, a, b, c, *(unsigned*)((char*)self + 256), 130,
                *(unsigned*)((char*)self + 260), 768, 0);
}

extern "C" void fn_030dd00c(void* self, unsigned, unsigned a, unsigned b, unsigned c) {
    fn_030dcd2c(self, a, b, c, *(unsigned*)((char*)self + 288), 34, *(unsigned*)((char*)self + 292),
                192, 0);
}

extern "C" void fn_030dd050(void* self, unsigned, unsigned a, unsigned b, unsigned c) {
    fn_030dcd2c(self, a, b, c, *(unsigned*)((char*)self + 296), 66, *(unsigned*)((char*)self + 300),
                384, 0);
}

extern "C" void* fn_030de0e0(void* context) {
    if (!context)
        context = fn_0308e578(12);
    if (context) {
        *static_cast<unsigned*>(context) = 0;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 8) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 4) = 0;
    }
    return context;
}

extern "C" void fn_0434c518(int, int, int);

extern "C" void fn_030de8d4(int value, int index) { fn_0434c518(value + 16, 0, index ^ 1); }

extern "C" void fn_030a5ab4(void* object, unsigned flags);

extern "C" void fn_030dea80(void* object, unsigned flags) {
    teardown::destroy<fn_030a5ab4, 0, 0>(object, flags);
}

extern "C" void fn_0434ca80(int);

extern "C" void fn_030dead4(int value) { fn_0434ca80(value + 16); }

struct OSEvent;

// coreinit OSSignalEvent import thunk.
extern "C" void fn_0434c940(OSEvent* event);

extern "C" void fn_030deb24(void* owner) {
    fn_0434c940(reinterpret_cast<OSEvent*>(static_cast<unsigned char*>(owner) + 16));
}

extern "C" void fn_0434c768(int);

extern "C" void fn_030deb2c(int value) { fn_0434c768(value + 16); }

extern "C" void fn_030deb88(ProcAccessor* accessor);

extern "C" void fn_030debc8(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_030deb88(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

typedef int s32;

extern "C" void* fn_0308e5b4(unsigned int, void*, int);

extern "C" void fn_0434c528(void*, void*, void*);

extern "C" void fn_030dec18(s32* array, s32 count, void* heap, void* unused) {
    void* buffer;

    if (count > 0) {
        buffer = fn_0308e5b4(count * 0x10, heap, 4);
        *array = (s32)buffer;
        fn_0434c528(array + 1, buffer, (void*)count);
    }
}

extern "C" void fn_0434c550(int);

extern "C" void fn_030dee00(int value) { fn_0434c550(value + 16); }

extern "C" void fn_030dee84(void* object, unsigned flags) {
    teardown::destroy<fn_030a5ab4, 0, 0>(object, flags);
}

extern "C" void fn_030df838(unsigned* output) {
    output[26] = 5u;
    output[31] = 0u;
    output[30] = 0u;
    output[3] = 0u;
}

extern "C" int fn_030df858(int value, int index, void* object) {
    *(int*)object = 0;
    return 1;
}

extern "C" bool fn_030df868(void* p) { return false; }

extern "C" unsigned fn_030df8b8(void* p) { return *(unsigned*)((char*)p + 120); }

extern "C" unsigned char data_1027d260[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" void fn_030dea80(void* object, unsigned flags);

extern "C" void fn_030dfe90(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_1027d260;
            (*(const void**)((char*)object + 24)) = table;
        }
        fn_030dea80((char*)object + 208, 2U);
        fn_030bbd6c(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_030dfefc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_030dffac(void* object, int value) {
    return ((*(int*)((char*)object + 4)) ^ value) == 0;
}

using runtime_tag_query::Token;

extern "C" unsigned data_10485cd8;

extern "C" RuntimeTag data_10485cdc;

extern "C" const RuntimeVTable data_1027d3b0;

extern "C" unsigned char data_1054ae5c[];

typedef Token<&data_10485cd8, &data_10485cdc, &data_1027d3b0> DerivedType;

extern "C" bool fn_03797790(const void* object, int flag);

namespace {
struct Base;
typedef bool (*DerivedQuery)(const Base* object, const RuntimeTag* type);

struct Base {
    unsigned char unknown_00[232];
    void* const* vtable;
};

struct Derived : Base {
    unsigned char unknown_ec[748];
    void* value;
};
typedef char DerivedSize[sizeof(Derived) == 988 ? 1 : -1];

inline bool is_derived_from(const Base* object) {
    const RuntimeTag* type = &DerivedType::get();
    return reinterpret_cast<DerivedQuery>(object->vtable[3])(object, type);
}

inline Derived* cast_derived(Base* object) {
    if (object != 0 && is_derived_from(object))
        return static_cast<Derived*>(object);
    return 0;
}
} // namespace

extern "C" void* fn_030e0414(const ProcAccessor* accessor) {
    Derived* derived = cast_derived(static_cast<Base*>(accessor->proc));
    if (derived && !fn_03797790(derived, 46))
        return derived->value;
    return data_1054ae5c;
}

extern "C" void fn_030e3a98(int a0, int a1, int a2) {}
