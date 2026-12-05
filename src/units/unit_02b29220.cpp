extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02b27c14(void* storage) {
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

extern "C" unsigned data_1050a680;

extern "C" float data_1050a684;

extern "C" float data_1050a688;

extern "C" unsigned data_1050a68c;

extern "C" const float data_101ac3c8;

extern "C" const float data_101ac3cc;

extern "C" void fn_02b29220() {
    data_1050a680 = 0;
    data_1050a684 = data_101ac3c8;
    data_1050a688 = data_101ac3cc;
    data_1050a68c = 0x8004efu;
}
