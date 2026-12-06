namespace {
struct InferredObject {
    unsigned char unknown_0[84];
    float value;
};
} // namespace

extern "C" int fn_03bbbda0(const void* firstContext, const void* secondContext) {
    const InferredObject* first = static_cast<const InferredObject*>(firstContext);
    const InferredObject* second = static_cast<const InferredObject*>(secondContext);
    float left = first->value;
    float right = second->value;
    if (left < right)
        return 1;
    if (left > right)
        return -1;
    return 0;
}

extern "C" int fn_03bbbdcc(void* p, void* q) {
    if (*(float*)((char*)p + 84) < *(float*)((char*)q + 84))
        return -1;
    return *(float*)((char*)p + 84) > *(float*)((char*)q + 84);
}

extern "C" int fn_03bbc008(void* p, void* q) {
    if (*(float*)((char*)p + 132) < *(float*)((char*)q + 132))
        return -1;
    return *(float*)((char*)p + 132) > *(float*)((char*)q + 132);
}

extern "C" int fn_03bbc058(void* p, void* q) {
    if (*(float*)((char*)p + 136) < *(float*)((char*)q + 136))
        return -1;
    return *(float*)((char*)p + 136) > *(float*)((char*)q + 136);
}

extern "C" int fn_03bbc0a8(void* p, void* q) {
    if (*(float*)((char*)p + 140) < *(float*)((char*)q + 140))
        return -1;
    return *(float*)((char*)p + 140) > *(float*)((char*)q + 140);
}

extern "C" int fn_03bbc0f8(void* p, void* q) {
    if (*(float*)((char*)p + 144) < *(float*)((char*)q + 144))
        return -1;
    return *(float*)((char*)p + 144) > *(float*)((char*)q + 144);
}

extern "C" const float data_103cccc4;

extern "C" void fn_03bbca94(void* p) {
    *(float*)((char*)p + 132) = data_103cccc4;
    *((unsigned char*)p + 124) = 1;
}

extern "C" void fn_03bbcaac(void* p) {
    *(float*)((char*)p + 132) = data_103cccc4;
    *((unsigned char*)p + 124) = 0;
}
