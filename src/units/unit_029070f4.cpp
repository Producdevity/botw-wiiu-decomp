#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029069fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10160b54[];

extern "C" void* fn_02906a50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10160b54;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_02906abc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02906b10(void*, void*) { return true; }

extern "C" void fn_02906f88(void*) {}

extern "C" unsigned data_104f0388;

extern "C" float data_104f038c;

extern "C" float data_104f0390;

extern "C" unsigned data_104f0394;

extern "C" const float data_10160b4c;

extern "C" const float data_10160b50;

extern "C" void fn_029070f4() {
    data_104f0388 = 0;
    data_104f038c = data_10160b4c;
    data_104f0390 = data_10160b50;
    data_104f0394 = 0x8004efu;
}

extern "C" bool fn_02907134(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02907178(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029072ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029072f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02907304(void*) { return false; }

extern "C" bool fn_0290730c(void*) { return false; }

extern "C" bool fn_02907314(void* p) { return true; }

extern "C" bool fn_0290731c(void* p) { return false; }

extern "C" bool fn_02907324(void* p) { return false; }

extern "C" bool fn_0290732c(void*) { return true; }

extern "C" void fn_02907334(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02907620(const void* object) {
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

extern "C" void* fn_02907628(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02907648(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02907650(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd10, data_1048dd0c, data_10160ae0, Token,
                            data_10485ed8, data_10486e88, data_10160ad0, Token, data_10485ed0,
                            data_10486d38, data_10160ac0);

extern "C" bool fn_0290765c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
