extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02b525c0(void* storage) {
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

extern "C" unsigned data_1050bcd4;

extern "C" float data_1050bcd8;

extern "C" float data_1050bcdc;

extern "C" unsigned data_1050bce0;

extern "C" const float data_101af228;

extern "C" const float data_101af22c;

extern "C" void fn_02b52a88() {
    data_1050bcd4 = 0;
    data_1050bcd8 = data_101af228;
    data_1050bcdc = data_101af22c;
    data_1050bce0 = 0x8004efu;
}
