#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10113558[];

extern "C" void* fn_026d166c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10113558;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026d16d0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026d1724(void*, void*) { return true; }

extern "C" int fn_029fc3b4(void*, void*, int);

extern "C" int fn_02b62a40(void);

extern "C" void* data_10463578;

namespace {
struct Actor {
    char unknown_0[0x204];
    float x;
    char unknown_208[0xC];
    float y;
    char unknown_218[0xC];
    float z;
};
} // namespace

extern "C" int fn_026d172c(void** object) {
    struct {
        float x;
        float y;
        float z;
    } position;
    Actor* actor = (Actor*)*object;
    position.x = actor->x;
    void* world = data_10463578;
    position.y = actor->y;
    position.z = actor->z;
    if ((world != 0) && ((fn_029fc3b4(world, &position.x, 1) != 0) ||
                         (fn_029fc3b4(world, (void*)(fn_02b62a40()), 1) != 0))) {
        return 1;
    }
    return 0;
}

extern "C" void fn_026d1838(void*) {}

extern "C" bool fn_026d1894(void*) { return false; }

extern "C" bool fn_026d189c(void*) { return false; }

extern "C" bool fn_026d18a4(void* p) { return true; }

extern "C" bool fn_026d18ac(void* p) { return false; }

extern "C" bool fn_026d18b4(void* p) { return false; }

extern "C" bool fn_026d18bc(void*) { return true; }

extern "C" void fn_026d18c4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026d18d4(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026d18dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d18fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d1904(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6bc, data_1048c6c0, data_10113520, Token,
                            data_10485ed8, data_10486e88, data_10113510, Token, data_10485ed0,
                            data_10486d38, data_10113500);

extern "C" bool fn_026d1910(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
