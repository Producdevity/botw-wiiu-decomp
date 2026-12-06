#include "botw/runtime_tag_query.h"
#include "botw/safe_string.h"
#include "botw/member_callback.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" char* data_1047c2b8;

extern "C" unsigned char fn_0294ba8c() { return *(unsigned char*)(data_1047c2b8 + 45); }

namespace {
struct InferredInner {
    char* pointer;
};
struct InferredObject {
    unsigned char unknown_0[948];
    InferredInner* inner;
};
} // namespace

extern "C" char* fn_0294c4ac(const void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredInner* inner = object->inner;
    if (!inner || !inner->pointer)
        return 0;
    return inner->pointer + 12;
}

extern "C" void fn_0294c588(int);

extern "C" void fn_0294c5c8(int value) { fn_0294c588(value); }

using runtime_tag_query::Token;

extern "C" unsigned data_104867bc;

extern "C" RuntimeTag data_104867b8;

extern "C" const RuntimeVTable data_1016d5bc;

typedef Token<&data_104867bc, &data_104867b8, &data_1016d5bc> DerivedType;

namespace {
struct Base;
typedef bool (*DerivedQuery)(const Base* object, const RuntimeTag* type);

struct Base {
    unsigned char unknown_0[232];
    void* const* vtable;
};

struct Derived : Base {
    unsigned char fields[1880];
    unsigned char component[4];
};

inline bool is_derived_from(const Base* object) {
    const RuntimeTag* type = &DerivedType::get();
    return object != 0 && reinterpret_cast<DerivedQuery>(object->vtable[3])(object, type);
}

inline Derived* cast_derived(Base* object) {
    if (is_derived_from(object))
        return static_cast<Derived*>(object);
    return 0;
}
} // namespace

namespace {
inline unsigned char* impl(Base* object) {
    Derived* derived = cast_derived(object);
    if (!derived)
        return 0;
    return derived->component;
}
} // namespace

extern "C" unsigned char* fn_0294e3b8(void* object) { return impl(static_cast<Base*>(object)); }

extern "C" int fn_0294fbc0(void);

extern "C" int fn_0249ea00(void* context);

extern "C" int fn_0294fc84(void* context) {
    void* component = (void*)fn_0294fbc0();
    if (component)
        return fn_0249ea00(component);
    return 0;
}

extern "C" int fn_0249ea78(void* context);

extern "C" int fn_0294fcb8(void* context) {
    void* component = (void*)fn_0294fbc0();
    if (component)
        return fn_0249ea78(component);
    return 0;
}

extern "C" int fn_0249f2d0(void* context);

extern "C" int fn_0294fcec(int context, int other) {
    void* component = (void*)fn_0294fbc0();
    if (component)
        return fn_0249f2d0(component);
    return 0;
}

extern "C" float data_1016d398;

namespace {
struct VirtualObject {
    char unknown_0[0xE8];
    void* const* vtable;
};
struct Target {
    char unknown_0[0x180];
    float value;
};
} // namespace

extern "C" float fn_0294fd20(void) {
    int instance = fn_0294fbc0();
    if (instance != 0) {
        Target* target = ((Target * (*)())((VirtualObject*)instance)->vtable[195])();
        if (target != 0) {
            return target->value;
        }
    }
    return data_1016d398;
}

extern "C" int fn_0249eb80(void* context);

extern "C" int fn_0294fd7c(void* context) {
    void* component = (void*)fn_0294fbc0();
    if (component)
        return fn_0249eb80(component);
    return 0;
}

extern "C" int fn_02c19940(void*);

extern "C" int fn_0294feb8(int context, int other) {
    void* component = (void*)fn_0294fbc0();
    if (component)
        return fn_02c19940(component);
    return 0;
}

struct Opaque_029505d0 {
    unsigned char unknown_0[948];
    void** value;
};

extern "C" void* fn_029505d0(const Opaque_029505d0* object) {
    return object->value ? *object->value : 0;
}

struct Opaque_029505d0;

extern "C" void* fn_029505d0(const Opaque_029505d0* object);

extern "C" void fn_03188c30();

extern "C" void fn_02950880(int handle) {
    if (fn_029505d0((const Opaque_029505d0*)handle) != 0) {
        fn_03188c30();
    }
}

extern "C" void fn_03188c88();

extern "C" void fn_029508d8(int handle) {
    if (fn_029505d0((const Opaque_029505d0*)handle) != 0) {
        fn_03188c88();
    }
}

extern "C" void fn_03188ca4();

extern "C" void fn_02950904(void* handle) {
    if (fn_029505d0(static_cast<const Opaque_029505d0*>(handle)) != 0) {
        fn_03188ca4();
    }
}

extern "C" char* fn_02950930(const void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredInner* inner = object->inner;
    if (!inner || !inner->pointer)
        return 0;
    return inner->pointer + 12;
}

extern "C" void fn_032c4568(int, int, void*);

extern "C" int fn_033943e0(void*, int);

namespace {
struct ActorVtable {
    unsigned char unknown_0[804];
    int (*getHandle)(void*);
};

struct Actor {
    unsigned char unknown_0[232];
    ActorVtable* vtable;
};

struct Source {
    unsigned char unknown_0[504];
    unsigned char data[1];
};
} // namespace

extern "C" void fn_029517e8(void* source, void* actor, int index) {
    int handle = ((Actor*)actor)->vtable->getHandle(actor);
    if (handle != 0) {
        fn_032c4568(handle, fn_033943e0(source, index), ((Source*)source)->data);
    }
}

extern "C" unsigned char data_1016d650[];

extern "C" unsigned char data_1016d648[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0339bd70(void*);

extern "C" void fn_0339bd18(void*, void*);

extern "C" void fn_029530a0(void* self) {
    SafeString key;
    if (true) {
        fn_0339bd70(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016d650;
        fn_0339bd18(self, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016d648;
    }
    fn_0339bd18(self, &key);
}

namespace {
struct Owner {
    unsigned char unknown_000[0x394];
    void* dispatcher;
};

} // namespace

extern "C" const MemberCallback data_1016d3bc;

namespace {
inline bool impl(Owner* owner, int event, int a, int b, int c) {
    void* dispatcher = owner->dispatcher;
    return fn_0370f324(dispatcher, event, a, b, c, data_1016d3bc, 1);
}
} // namespace

extern "C" bool fn_02953444(void* owner, int event, int a, int b, int c) {
    return impl(static_cast<Owner*>(owner), event, a, b, c);
}

extern "C" void* fn_02956de0(void*, int, int);

extern "C" void* fn_0295703c(void* object) { return fn_02956de0(object, 0, -1); }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0339488c(void*, void*);

extern "C" int fn_03396390(void*);

extern "C" u8 fn_02958850(void* object) {
    s32 result = 1;
    if ((fn_0339488c(object, (void*)0xA7E979DB) == 0) && (fn_03396390(object) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0295b144(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0295b218(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
