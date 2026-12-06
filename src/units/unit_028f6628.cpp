#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028e7f84(void* object, unsigned flags);

extern "C" void fn_028f6238(void* object, unsigned flags) {
    teardown::destroy<fn_028e7f84, 0, 0>(object, flags);
}

extern "C" unsigned char data_1015dc64[];

extern "C" unsigned char data_1015dc4c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028e85b4(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_028f64e0(void* self) {
    SafeString key;
    if (true) {
        fn_028e85b4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015dc64;
        fn_030e9d18(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015dc4c;
    }
    fn_030e9d18(self, (char*)self + 64, &key);
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02b5c8fc(void*);

namespace {
struct Entry {
    unsigned char unknown_0[4];
    u8 flags;
};

struct Object {
    void* owner;
    unsigned char unknown_4[0x3C];
    u8* enabled;
};
} // namespace

extern "C" s32 fn_028f655c(void* object_ptr) {
    if (*((Object*)object_ptr)->enabled != 0) {
        Entry* entry = (Entry*)fn_02b5c8fc(((Object*)object_ptr)->owner);
        if (entry != 0) {
            return (entry->flags >> 6U) & 1;
        }
    }
    return 0;
}

namespace {
struct Source {
    char unknown_0[0x44];
    int x;
    int y;
    int z;
};
struct Vec3i {
    int x;
    int y;
    int z;
};
} // namespace

extern "C" int fn_028f65f8(void* source, void* destination) {
    if (destination != 0) {
        ((Vec3i*)destination)->x = ((Source*)source)->x;
        ((Vec3i*)destination)->y = ((Source*)source)->y;
        ((Vec3i*)destination)->z = ((Source*)source)->z;
        return 1;
    }
    return 0;
}

extern "C" bool fn_028f667c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028f6688(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028f6694(void* p) { return false; }

extern "C" bool fn_028f669c(void* p) { return false; }

extern "C" bool fn_028f66a4(void* p) { return true; }

extern "C" bool fn_028f66ac(void* p) { return false; }

extern "C" bool fn_028f66b4(void* p) { return false; }

extern "C" bool fn_028f66bc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028f66d4(const void* object) {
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

extern "C" void* fn_028f66dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028f66fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028f6704(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dc4c, data_1048dc48, data_1015dbf4, Pointer,
                            data_1048c218, data_1048c21c, data_1015dbe4, Pointer, data_10485ed8,
                            data_10486e88, data_1015dbd4, Pointer, data_10485ed0, data_10486d38,
                            data_1015dbc4);

extern "C" bool fn_028f6860(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
