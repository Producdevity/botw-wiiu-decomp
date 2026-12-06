#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03bf8bd0(void*, void*);

namespace {
struct FlagsMemberCallTarget {
    char unknown_0[4];
    char member_4[4];
    int flags_8;
    char unknown_c[0x74];
    int value_80;
};
} // namespace

extern "C" void fn_039e2044(void* self, void* argument) {
    int flags = static_cast<FlagsMemberCallTarget*>(self)->flags_8;
    if (flags & 1) {
        fn_03bf8bd0(static_cast<FlagsMemberCallTarget*>(self)->member_4, argument);
    }
    int* field = &static_cast<FlagsMemberCallTarget*>(self)->value_80;
    *field = 0;
}

extern "C" int data_1047e368[];

extern "C" int fn_039e2160(int value) { return data_1047e368[value]; }

extern "C" int data_1047e338;

extern "C" int fn_039e3500() { return data_1047e338; }

extern "C" int data_1047e33c;

extern "C" int fn_039e350c() { return data_1047e33c; }

extern "C" unsigned char data_1035385c[];

extern "C" void* fn_039e3518() { return data_1035385c; }

namespace {
struct State {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_039e3fd8(void* context) {
    State* state = static_cast<State*>(context);
    state->first = 0;
    state->second = 0;
    return context;
}

extern "C" void fn_039e4020(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039e4034(void* object, int value, int index) {
    *(int*)object = value;
    *(int*)((char*)object + 4) = index;
}

extern "C" void fn_039e4040(const unsigned int* input, unsigned int* output) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_039e6a24(void*);

extern "C" void fn_039e6c54(unsigned char* flags) {
    if (*flags & 1) {
        fn_039e6a24(flags);
        int mask = ~1;
        *flags &= mask;
    }
}

extern "C" void fn_030b0cb8(unsigned int* destination, const unsigned int* source);

extern "C" void fn_039e6c9c(char* value, const unsigned int* index) {
    fn_030b0cb8((unsigned int*)(value + 108), index);
}

extern "C" unsigned data_10485e28;

extern "C" RuntimeTag data_10486b20;

extern "C" const RuntimeVTable data_10353c58;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10353c58; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486b20;
    if (data_10485e28 == 0) {
        data_10485e28 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_039e778c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_039e7814(void* p) { return true; }

extern "C" int fn_039e781c(void* p) { return -1; }

extern "C" bool fn_039e7888(void* p) { return false; }

extern "C" bool fn_039e7894(void* p) { return true; }

extern "C" int fn_039e78a0(void* p) { return -1; }

extern "C" int fn_039e78a8(void* p) { return -1; }

extern "C" bool fn_039e78b0(void* p) { return false; }

extern "C" const float data_10353e20;

extern "C" float fn_039e78bc(void* p) { return data_10353e20; }

extern "C" const unsigned char data_10549dd0[];

extern "C" const void* fn_039e78cc() { return data_10549dd0; }

extern "C" unsigned char data_1054a4fc[];

extern "C" void* fn_039e78d8() { return data_1054a4fc; }

extern "C" const float data_10353e1c;

extern "C" float fn_039e78f0(void* p) { return data_10353e1c; }

extern "C" bool fn_039e78fc(void* p) { return false; }

extern "C" bool fn_039e7910(void* p) { return true; }

extern "C" bool fn_039e791c(void* p) { return true; }

extern "C" bool fn_039e7924(void* p) { return false; }

extern "C" bool fn_039e792c(void* p) { return false; }

extern "C" bool fn_039e7938(void* p) { return false; }

extern "C" void fn_039e7940(void* p, unsigned char v) { *((unsigned char*)p + 2) = v; }

extern "C" bool fn_039e7948(void* p) { return false; }

extern "C" bool fn_039e796c(void* p) { return true; }

extern "C" unsigned fn_039f2854(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_039f37f8(void* context) {
    if (!context)
        context = fn_0308e578(8);
    if (context) {
        *static_cast<unsigned*>(context) = 1;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 5) = 1;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 4) = 1;
    }
    return context;
}

extern "C" bool fn_039f3978(void* p) { return false; }

extern "C" void fn_0399e6e4(void* object, unsigned flags);

extern "C" void fn_039f39dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0399e6e4, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct OwnedBuffer;

extern "C" void fn_0308ead0(OwnedBuffer*);

extern "C" s32 data_1035439c;

extern "C" void fn_039f5a0c(s32** object, s32 flags) {
    if (object != 0) {
        *object = &data_1035439c;
        fn_0308ead0((OwnedBuffer*)(object + 2));
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_039f5e2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1047e3e4;

extern "C" void fn_039f5fa0(int value) { data_1047e3e4 = value; }

extern "C" void fn_039f5fac(int, void*) {}

typedef unsigned char u8;

namespace {
struct ObjectView {
    unsigned char unknown_0[0x18];
    s32* vtable;
    u8* data;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03b2c334(void*);

extern "C" const unsigned char data_10354484[];

extern "C" s32 data_103546bc;

extern "C" void* fn_039f5fd0(void* object) {
    ObjectView* view;

    view = (ObjectView*)object;
    if ((view != 0) || (view = (ObjectView*)fn_0308e578(0xCC8U), ((view == 0) == 0))) {
        fn_03b2c334(view);
        view->vtable = &data_103546bc;
        view->data = (u8*)(data_10354484);
    }
    return view;
}

extern "C" const unsigned char data_103544f4[];

extern "C" s32 data_103548b4;

extern "C" void* fn_039f6030(void* object) {
    ObjectView* view;

    view = (ObjectView*)object;
    if ((view != 0) || (view = (ObjectView*)fn_0308e578(0xCC8U), ((view == 0) == 0))) {
        fn_03b2c334(view);
        view->vtable = &data_103548b4;
        view->data = (u8*)(data_103544f4);
    }
    return view;
}

extern "C" void* fn_039f65d0(void* p) { return (char*)p + 124; }

extern "C" int fn_039f65e8(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_03b29504(void* object, unsigned flags);

extern "C" void fn_039f65f4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10354484;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03b29504(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_103544bc[];

extern "C" void fn_03b296fc(void* object, unsigned flags);

extern "C" void fn_039f6654(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_103544bc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03b296fc(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_039f66b4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_103544f4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03b29504(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_1035452c[];

extern "C" void fn_039f6714(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1035452c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03b296fc(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_10354ccc[];

extern "C" void fn_02c33898(void* object, unsigned flags);

extern "C" void fn_039f6774(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10354ccc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_02c33898(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_10354de4[];

extern "C" void fn_02c338f8(void* object, unsigned flags);

extern "C" void fn_039f67d4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10354de4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_02c338f8(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_039f6868(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_039f6a98(void* p) { return true; }

extern "C" bool fn_039f6aa0(void* p) { return true; }

extern "C" void* fn_039f6ae4(void* p) { return (char*)p + 64; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490bc0, data_104974e0, data_10354474, Token,
                            data_10490bb0, data_104974dc, data_10354464, Token, data_10490ba8,
                            data_10493bd0, data_10354434);

extern "C" bool fn_039f6d98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
