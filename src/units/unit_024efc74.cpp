#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/virtual_child_forwarding.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024eedf8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100ce064[];

extern "C" unsigned char data_100ce06c[];

extern "C" unsigned char data_100ce07c[];

extern "C" unsigned char data_100ce088[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct AssassinBossFirstBattleMove {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_024efbc0(AssassinBossFirstBattleMove* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100ce064;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ce06c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ce07c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ce088;
    }
    fn_030e9aa8(self, &self->params[3], &key);
}

extern "C" bool fn_024efcc8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024efe3c(void* p) { return false; }

extern "C" bool fn_024efe44(void* p) { return false; }

extern "C" bool fn_024efe4c(void* p) { return true; }

extern "C" bool fn_024efe54(void* p) { return false; }

extern "C" bool fn_024efe5c(void* p) { return false; }

extern "C" bool fn_024efe64(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024effc8(const void* object) {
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

extern "C" void* fn_024effd0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024efff0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024efff8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b42c, data_1048b428, data_100cdfc8, Token,
                            data_10485ed8, data_10486e88, data_100cdfb8, Token, data_10485ed0,
                            data_10486d38, data_100cdfa8);

extern "C" bool fn_024f0004(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_024f00c0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024f00fc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}
