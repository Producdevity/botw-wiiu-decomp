#include "botw/runtime_type_chain.h"

extern "C" void fn_0254bff4(void*);

extern "C" void fn_0294f720(void*, int, void*);

extern "C" void fn_0339bd70(void*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x140];
    char field_144;
};
} // namespace

extern "C" void fn_027640f8(void** object) {
    Object* self = (Object*)object;
    fn_0254bff4(object);
    fn_0339bd70(self->owner);
    fn_0294f720(self->owner, 4, &self->field_144);
}

extern "C" void fn_0254d1fc(void*);

extern "C" void fn_0294f828(void*, void*);

extern "C" void fn_029530a0(void*);

extern "C" void fn_0276471c(void** object) {
    Object* self = (Object*)object;
    fn_029530a0(self->owner);
    fn_0294f828(self->owner, &self->field_144);
    fn_0254d1fc(object);
}

extern "C" bool fn_02764ae8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02764af4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02764b00(void* p) { return false; }

extern "C" bool fn_02764b08(void* p) { return false; }

extern "C" bool fn_02764b10(void* p) { return true; }

extern "C" bool fn_02764b18(void* p) { return false; }

extern "C" bool fn_02764b20(void* p) { return false; }

extern "C" bool fn_02764b28(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02764b40(const void* object) {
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

extern "C" void* fn_02764b48(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02764b68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02764b70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc58, data_1048cc5c, data_10127aa8, Pointer,
                            data_1048b8a4, data_1048b8a0, data_10127a70, Pointer, data_10485ed8,
                            data_10486e88, data_10127a60, Pointer, data_10485ed0, data_10486d38,
                            data_10127a50);

extern "C" bool fn_02764b7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
