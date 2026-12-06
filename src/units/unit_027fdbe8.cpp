#include "botw/runtime_type_chain.h"

extern "C" bool fn_027fb758(char* self, unsigned mask) {
    return (*(unsigned*)(*(char**)(self + 212) + 2572) & mask) != 0;
}

typedef int s32;

extern "C" void fn_03797a04(void*, int, void*, void*);

namespace {
struct Component {
    unsigned char unknown_0[4];
    s32 state;
};

struct Entity {
    unsigned char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_027fc090(void** object) {
    Entity* entity = (Entity*)*object;
    Component* component = (Component*)((void* (*)(void*))entity->vtable[271])(entity);
    if (component != 0) {
        component->state = 0;
    }
    fn_03797a04(*object, 4, 0, 0);
}

extern "C" bool fn_027fdf1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027fdf28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027fdf34(void* p) { return false; }

extern "C" bool fn_027fdf3c(void* p) { return false; }

extern "C" bool fn_027fdf44(void* p) { return true; }

extern "C" bool fn_027fdf4c(void* p) { return false; }

extern "C" bool fn_027fdf54(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027fdf6c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_027fdf74(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027fdf94(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027fdf9c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb18, data_1048bb1c, data_1013975c, Token,
                            data_10485ed8, data_10486e88, data_1013974c, Token, data_10485ed0,
                            data_10486d38, data_1013973c);

extern "C" bool fn_027fdfac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
