extern "C" void fn_02b27174(void* arg0);

namespace {
struct Slot {
    char data[0x16C];
    int active;
    char unknown_170[4];
};

struct Object {
    char unknown_0[0xEE8];
    Slot slots[3];
};
} // namespace

extern "C" void fn_02475d30(void* object) {
    if (((Object*)object)->slots[0].active != 0) {
        fn_02b27174(((Object*)object)->slots[0].data);
    }
    if (((Object*)object)->slots[1].active != 0) {
        fn_02b27174(((Object*)object)->slots[1].data);
    }
    if (((Object*)object)->slots[2].active != 0) {
        fn_02b27174(((Object*)object)->slots[2].data);
    }
}

extern "C" bool fn_024790dc(void* p) { return false; }

extern "C" bool fn_024790e8(void* p) { return false; }

extern "C" bool fn_024790f0(void* p) { return false; }

extern "C" bool fn_02479100(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0247919c(void* storage) {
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

extern "C" const float data_100bf830;

extern "C" float fn_0247922c(void* p) { return data_100bf830; }
