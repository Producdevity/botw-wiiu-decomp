extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_035716c4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03571a90(void* storage) {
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

extern "C" void fn_03571ad0(int, void*) {}

extern "C" void fn_03571ad4() {}

extern "C" char* data_1047c390;

extern "C" int fn_03571ad8() { return *(int*)((char*)data_1047c390 + 64); }
