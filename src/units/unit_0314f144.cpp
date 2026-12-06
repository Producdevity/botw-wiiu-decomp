#include "botw/teardown.h"
#include "botw/ptr_array.h"
#include "botw/field_accessors.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0314d488(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_0314d614(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0314d68c(void* p) { return (char*)p + 68; }

extern "C" unsigned char* fn_0314d698(unsigned char* object) { return object + 12; }

extern "C" void* fn_0314d6a0(void* p) { return (char*)p + 24; }

extern "C" float fn_0314d6c0(void* p) { return *(float*)((char*)p + 60); }

extern "C" float fn_0314d6c8(void* p) { return *(float*)((char*)p + 64); }

struct FieldOwner {
    char unknown_0[0xc];
    void* value;
};

extern "C" void* fn_0314dae8(const FieldOwner* owner) { return owner->value; }

namespace {

struct Owner {
    unsigned char unknown_0[12];
    PtrArray items;
};

} // namespace

extern "C" void* fn_0314daf0(void* owner, int index) {
    Owner* self = static_cast<Owner*>(owner);
    if (index < 0 || self->items.count <= index)
        return 0;
    return *ptr_array_slot(&self->items, index);
}

extern "C" void* fn_0314db28(void* owner, int index) {
    Owner* self = static_cast<Owner*>(owner);
    if (index < 0 || self->items.count <= index)
        return 0;
    return *ptr_array_slot(&self->items, index);
}

struct Opaque_0314dbe4 {
    unsigned int value;
};

extern "C" unsigned int fn_0314dbe4(const Opaque_0314dbe4* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

namespace {
struct ObjectView {
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_0314dbf0(const void* context) {
    const ObjectView* object = static_cast<const ObjectView*>(context);
    return (object->value >> 1) & 1u;
}

extern "C" void fn_0314dd84(void*, void*, void*, float);

extern "C" void fn_0314e2f8(void* value, void* index, int pad2, float arg3) {
    fn_0314dd84(value, index, 0, arg3);
}

extern "C" void* fn_0314e34c(void* p) { return (char*)p + 4; }

extern "C" unsigned fn_0314e354(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_0314e5c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void fn_0314d7b4(void*);

extern "C" s32 data_10286b78;

namespace {
struct Object {
    unsigned char unknown_0[0x1C];
    s32* vtable;
};
} // namespace

extern "C" void* fn_0314e648(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x20U), ((result == 0) == 0))) {
        fn_0314d7b4(result);
        ((Object*)result)->vtable = &data_10286b78;
    }
    return result;
}

extern "C" void fn_0314d860(void* object, unsigned flags);

extern "C" void fn_0314e69c(void* object, unsigned flags) {
    teardown::destroy<fn_0314d860, 0, 0>(object, flags);
}

extern "C" void fn_0314e780(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0314e648(void*);

extern "C" s32 data_10286bd0;

extern "C" void* fn_0314e804(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x20U), ((result == 0) == 0))) {
        fn_0314e648(result);
        ((Object*)result)->vtable = &data_10286bd0;
    }
    return result;
}

extern "C" void fn_0314e69c(void* object, unsigned flags);

extern "C" void fn_0314e858(void* object, unsigned flags) {
    teardown::destroy<fn_0314e69c, 0, 0>(object, flags);
}

extern "C" unsigned fn_0314e9f4(void* p) { return *(unsigned*)((char*)p + 80); }

extern "C" unsigned fn_0314e9fc(void* p) { return *(unsigned*)((char*)p + 84); }

extern "C" s32 data_10286ac8;

extern "C" void* fn_0314eb84(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x20U), ((result == 0) == 0))) {
        fn_0314d7b4(result);
        ((Object*)result)->vtable = &data_10286ac8;
    }
    return result;
}

extern "C" void fn_0314ebd8(void* object, unsigned flags) {
    teardown::destroy<fn_0314d860, 0, 0>(object, flags);
}

extern "C" void* fn_0308e5a0(unsigned int size, void* allocator, int alignment);

extern "C" void fn_0314e8dc(void* object, void* owner);

extern "C" void fn_0314ec2c(void* p, void* allocator) {
    void* object = fn_0308e5a0(88, allocator, 4);
    if (object)
        fn_0314e8dc(object, p);
}

extern "C" void fn_0314e988(void* object, unsigned flags);

extern "C" void fn_0314ece0(void* object, unsigned flags) {
    teardown::destroy<fn_0314e988, 0, 0>(object, flags);
}

extern "C" unsigned fn_0314ed34(void* p) { return *(unsigned*)((char*)p + 92); }

extern "C" void fn_0314ebd8(void* object, unsigned flags);

extern "C" void fn_0314ee40(void* object, unsigned flags) {
    teardown::destroy<fn_0314ebd8, 0, 0>(object, flags);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_0314ee94(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 2) & 0x1u);
}

struct Opaque_0314eea0 {
    unsigned int value;
};

extern "C" unsigned int fn_0314eea0(const Opaque_0314eea0* object) {
    return ((static_cast<unsigned int>(object->value) >> 4) & 0x1u);
}

extern "C" unsigned int fn_0314eeac(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 5) & 0x1u);
}

extern "C" unsigned fn_0314eeb8(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" void fn_0314ec70(void* object, void* owner);

extern "C" void fn_0314eee0(void* p, void* allocator) {
    void* object = fn_0308e5a0(96, allocator, 4);
    if (object)
        fn_0314ec70(object, p);
}
