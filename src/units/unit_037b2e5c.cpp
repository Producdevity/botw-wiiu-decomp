#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

struct LinkedState {
    char unknown_0[0x50];
    void* value;
};

struct StateOwner {
    char unknown_0[0x3a0];
    LinkedState* state;
};

extern "C" void* fn_037966a8(void* context) {
    LinkedState* state = static_cast<StateOwner*>(context)->state;
    if (state == 0) {
        return 0;
    }
    return state->value;
}

namespace {

struct ValueStoreTarget {
    unsigned char unknown_0[0x328];
    void* value;
};

} // namespace

extern "C" bool fn_03797790(const void* object, int flag);

extern "C" void fn_03798804(void* object, void* value) {
    if (!fn_03797790(object, 5))
        static_cast<ValueStoreTarget*>(object)->value = value;
}

extern "C" void* fn_037988bc(void* p) { return (char*)p + 652; }

namespace {
struct InferredObject {
    unsigned char unknown_0[924];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_03798bf0(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return object->value + 84u;
}

extern "C" bool fn_03798bfc(void* object, int value) { return fn_03797790(object, 8); }

extern "C" void fn_034c1ca8(void*, int);

extern "C" void fn_0380fa5c(void*, int);

namespace {
struct Child {
    char unknown_0[0x58];
    void* target;
};
struct Owner {
    char unknown_0[0x3A0];
    Child* child;
};
} // namespace

extern "C" void fn_03798d40(void* object) {
    Owner* owner = (Owner*)object;
    Child* child;
    void* target;

    child = owner->child;
    if (child != 0) {
        target = child->target;
        if (target != 0) {
            fn_0380fa5c(target, 0);
            fn_034c1ca8(child, 1);
        }
    }
}

extern "C" void fn_03798d90(void* object) {
    Owner* owner = (Owner*)object;
    Child* child;
    void* target;

    child = owner->child;
    if (child != 0) {
        target = child->target;
        if (target != 0) {
            fn_0380fa5c(target, 2);
            fn_034c1ca8(child, 0);
        }
    }
}

extern "C" void* fn_037966a8(void*);

extern "C" unsigned fn_0344c5c4(void* p);

namespace {
struct Actor {
    char unknown_0[0xF4];
    int value;
};
} // namespace

extern "C" int fn_03798e3c(void* actor) {
    void* link = fn_037966a8(actor);
    if (link != 0) {
        unsigned body = fn_0344c5c4(link);
        if (body != 0) {
            return body;
        }
    }
    return ((Actor*)actor)->value;
}

extern "C" int fn_03798e3c(void*);

extern "C" void fn_03798f68(void* context);

extern "C" void fn_03798fa4(void* context);

struct Opaque_fn_03798fb0 {
    unsigned char unknown_0[248];
    unsigned int field_f8;
};

extern "C" void fn_03798fb0(Opaque_fn_03798fb0* object, unsigned int value) {
    unsigned int id = value;
    if (id) {
        if (id == fn_03798e3c(object)) {
            fn_03798f68(object);
        }
        if (id == object->field_f8) {
            fn_03798fa4(object);
        }
    }
}

typedef int s32;

typedef float f32;

struct BodyOwner;

extern "C" float fn_0348cd20(const BodyOwner*);

extern "C" const float data_1031a78c;

extern "C" f32 fn_037998fc(void* actor) {
    s32 owner;

    owner = fn_03798e3c(actor);
    if (owner != 0) {
        return fn_0348cd20((struct BodyOwner*)owner);
    }
    return data_1031a78c;
}

extern "C" void* fn_03799c68(void* self) {
    void* child = *reinterpret_cast<void**>(static_cast<char*>(self) + 928);
    if (child)
        return *reinterpret_cast<void**>(static_cast<char*>(child) + 140);
    return child;
}

extern "C" bool fn_03797790(const void*, int);

extern "C" void fn_037977dc(void*, int);

extern "C" void fn_037978e4(void*, int);

extern "C" void fn_03799c7c(void* object) {
    if (fn_03797790(object, 0) == 0) {
        fn_037978e4(object, 0);
    }
    fn_037977dc(object, 1);
}

extern "C" void fn_03799ccc(void* value) { fn_037977dc(value, 0); }

extern "C" void fn_03799ccc(void*);

extern "C" void fn_03799cd4(void*, int);

extern "C" void fn_03799d28(void* object) {
    if (fn_03797790(object, 1) != 0) {
        fn_03799ccc(object);
        fn_03799cd4(object, 1);
    }
}

extern "C" void fn_03799d74(int value) { fn_037978e4((void*)value, 1); }

struct Opaque_03799d7c {
    unsigned char unknown_000[1096];
    void* table;
};

extern "C" void* fn_032a12a0(void* table, unsigned int key);

extern "C" void* fn_03799d7c(Opaque_03799d7c* owner, unsigned int key) {
    void* result = owner->table;
    if (result)
        result = fn_032a12a0(result, key);
    return result;
}

struct Opaque_03799da8 {
    unsigned char unknown_000[1096];
    void* table;
};

extern "C" void* fn_032a1b6c(void* table, unsigned int key);

extern "C" void* fn_03799da8(Opaque_03799da8* owner, unsigned int key) {
    void* result = owner->table;
    if (result)
        result = fn_032a1b6c(result, key);
    return result;
}

extern "C" void fn_03626870(void*, void*, void*, void*, int);

extern "C" void fn_03799f3c(char* value, void* index, void* arg2, void* arg3, int arg4) {
    fn_03626870((void*)(value + 980), index, arg2, arg3, arg4);
}

extern "C" void fn_0362692c(int value, int result);

extern "C" void fn_03799f44(int value, int index) { fn_0362692c(value + 980, index); }

extern "C" int fn_0379a17c(void* object) {
    return ((((*(unsigned*)((char*)object + 1176)) >> 13) & 1) ^ 1) & 0xff;
}

extern "C" void fn_0379b91c(void* context);

extern "C" bool fn_0379b9c0(void* context) {
    fn_0379b91c(context);
    return true;
}

namespace {
struct Source {
    char unknown_0[0x10];
    unsigned value_10;
};

struct Target {
    char unknown_0[0x50];
    unsigned value_50;
};
} // namespace

extern "C" void* data_1046e118;

extern "C" int fn_0379e128(void* self, unsigned modulus) {
    if (data_1046e118 != 0) {
        return ((Source*)data_1046e118)->value_10 % modulus != ((Target*)self)->value_50 % modulus;
    }
    return 0;
}

extern "C" void fn_0379e270(unsigned char* p) {
    unsigned char v = p[1068];
    if (v)
        p[1068] = v - 1;
}

extern "C" void fn_037a1500(void* context) {
    __schedule_barrier();
    fn_03798f68(context);
    fn_03798fa4(context);
}

extern "C" int fn_037a25cc(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 924) + 200) + 584);
}

extern "C" void fn_037a335c(void* context);

extern "C" void fn_037a39a4(void* context);

extern "C" void fn_037a3c34(void* context) {
    __schedule_barrier();
    fn_037a335c(context);
    fn_037a39a4(context);
}

extern "C" int fn_031cbcb4(void*, void*);

extern "C" void fn_0379c1b4(void*, void*, void*);

extern "C" int data_1046d3ac;

extern "C" void fn_037a3d84(void* object, s32 flag) {
    if (flag == 0) {
        fn_0379c1b4(object, (void*)0x3F, (void*)(fn_031cbcb4((void*)data_1046d3ac, object)));
    }
}

extern "C" void fn_037968c8(void*, int, int);

extern "C" void fn_037a5ce4(void* object) { fn_037968c8(object, 13, 0x1); }

extern "C" void fn_037a6900(void* p, float v) { *(float*)((char*)p + 1140) = v; }

extern "C" float fn_037b1394(void* p) {
    return *(float*)((char*)p + 828) * *(float*)((char*)p + 824) * *(float*)((char*)p + 820);
}

extern "C" void fn_037b153c(void* object, void* other, int value) {
    int second = *(int*)other;
    *(int*)((char*)object + 1156) = value;
    *(int*)((char*)object + 1152) = second;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_037b37ac(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_037b37e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b3dec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b3e00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b40ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b40c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b42bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b42d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b4454(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b4468(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b4488(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037b4674(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_037b4830(void* p) { return true; }

extern "C" bool fn_037b483c(void* p) { return true; }

extern "C" bool fn_037b4878(void* p) { return true; }

extern "C" bool fn_037b4880(void* p) { return true; }

extern "C" void fn_037b4a64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_1031a238, Token,
                            data_10485ef8, data_10491370, data_1031a218, Token, data_10485ef4,
                            data_10491324, data_10319fa0);

extern "C" bool fn_037b4a78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_037b4b34(void* p) { return 20; }

extern "C" int fn_037b4b3c(void* p) { return 4; }

extern "C" int fn_037b4c54(void* p) { return 316; }

extern "C" unsigned char data_1057f47c[];

extern "C" void* fn_037b4dd0() { return data_1057f47c; }

extern "C" void fn_037b4ddc(void* object) {}

extern "C" bool fn_037b4df0(void* p) { return false; }

extern "C" float fn_037b4e34(void* p) { return data_1031a78c; }

extern "C" bool fn_037b4e40(void* p) { return false; }

extern "C" bool fn_037b4e48(void* p) { return false; }

extern "C" bool fn_037b4e58(void* p) { return false; }

extern "C" bool fn_037b4e60(void* p) { return false; }

extern "C" bool fn_037b4e68(void* p) { return false; }

extern "C" bool fn_037b4e74(void* p) { return (*(unsigned*)((char*)p + 868) >> 6) & 1; }

extern "C" void fn_037b4e80() {}

extern "C" void fn_037b4e84() {}

extern "C" bool fn_037b4ea8(void* p) { return true; }

extern "C" bool fn_037b4ed4(void* p) { return true; }

extern "C" bool fn_037b4edc(void* p) { return false; }

extern "C" bool fn_037b4ee4(void* p) { return false; }

extern "C" bool fn_037b4eec(void* p) { return false; }

extern "C" bool fn_037b4ef4(void* p) { return true; }

extern "C" bool fn_037b4efc(void* p) { return false; }

extern "C" bool fn_037b4f08(void* p) { return false; }

extern "C" void fn_037b4f10(int value, void* object, void* other) {
    *(int*)object = -1;
    *(int*)other = 0;
}

extern "C" bool fn_037b4f24(void* p) { return false; }

extern "C" bool fn_037b4f2c(void* p) { return false; }

extern "C" bool fn_037b4f34(void* p) { return false; }

extern "C" bool fn_037b4f3c(void* p) { return false; }

extern "C" bool fn_037b4f44(void* p) { return false; }

extern "C" bool fn_037b4f4c(void* p) { return true; }

extern "C" int fn_037b4fd8(void* p) { return 8; }

extern "C" bool fn_037b5074(void* p) { return false; }

extern "C" void fn_037b507c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
