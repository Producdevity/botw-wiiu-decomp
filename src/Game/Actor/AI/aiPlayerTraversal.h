#pragma once

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai::traversal {

inline void* actionManager() { return rawPtr(botw::global_at<gptr<void>, 0x1046ce48u>()); }

template <u32 ActorVtable> void interactWithTarget() {
    botw::GuestLocal<actor::ProcLink> link;
    botw::abi::call<void>(0x0378dca0u, link.ptr());
    botw::abi::call<void>(0x03172c48u, actionManager(), link.ptr());
    {
        actor::ActorAccess ref;
        ref.acquire<actor::RuntimeType{0x10485cd8u, 0x10485cdcu, ActorVtable}>(*link);
        void* proc = botw::abi::call<void*>(0x030e0578u, ref.ptr());
        void* target = botw::abi::call<void*>(0x030731f8u, proc, 0u);
        botw::abi::call<void>(0x02b785d8u, target);
    }
    botw::abi::call<void>(0x0378da14u, link.ptr());
}

inline void* input(const void* player) { return rawPtr(fieldAt<gptr<void>>(player, 0x1298u)); }

inline s32 contextAction(const void* player) { return fieldAt<be<s32>>(player, 0x16dcu); }

template <u32 ActorVtable, bool Swimming> bool tryContextAction(const ksys::act::ai::Ai& ai) {
    void* player = rawPtr(ai.mActor);
    if (contextAction(player) == -1 || botw::abi::call<u32>(0x02de42bcu, input(player), 0u) == 0u)
        return false;
    botw::abi::call<void>(0x03073758u, contextAction(rawPtr(ai.mActor)));
    player = rawPtr(ai.mActor);
    const s32 action = contextAction(player);
    if (action >= 22 && action <= 25) {
        botw::abi::call<void>(0x02d6cb54u, player);
        return true;
    }
    if constexpr (Swimming) {
        if (action == 21) {
            botw::abi::call<void>(0x031729e8u, actionManager(), nullptr);
            return true;
        }
    }
    if (action == 26 || action == 27)
        interactWithTarget<ActorVtable>();
    return false;
}

struct RayQuery {
    BOTW_PAD(0x00, 0x20);
    u8 hit;
    BOTW_PAD(0x21, 0x58 - 0x21);
    be<u32> material;
    BOTW_PAD(0x5c, 0xb4 - 0x5c);
};
BOTW_CHECK_SIZE(RayQuery, 0xb4);
BOTW_CHECK_OFFSET(RayQuery, hit, 0x20);
BOTW_CHECK_OFFSET(RayQuery, material, 0x58);

class Ray {
  public:
    explicit Ray(u32 mask) {
        botw::GuestLocal<be<u32>> layers(mask);
        botw::abi::call<void>(0x02e37e1cu, mQuery.ptr(), layers.ptr());
    }
    ~Ray() { botw::abi::call<void>(0x02e37ea8u, mQuery.ptr(), 2u); }

    bool cast(const sead::Vector3f& from, const sead::Vector3f& to) {
        botw::GuestLocal<sead::Vector3f> start(from);
        botw::GuestLocal<sead::Vector3f> end(to);
        botw::abi::call<void>(0x02e37f04u, mQuery.ptr(), start.ptr());
        botw::abi::call<void>(0x02e37f54u, mQuery.ptr(), end.ptr());
        botw::abi::call<void>(0x02e37efcu, mQuery.ptr());
        return mQuery->hit != 0;
    }

    u32 material() const { return (static_cast<u32>(mQuery->material) >> 15) & 31u; }
    RayQuery* query() { return mQuery.ptr(); }

  private:
    botw::GuestLocal<RayQuery> mQuery;
};

inline sead::Vector3f forward(const void* player) {
    sead::Vector3f dir{fieldAt<be<f32>>(player, 0x1570u), fieldAt<be<f32>>(player, 0x1580u),
                       fieldAt<be<f32>>(player, 0x1590u)};
    normalize(dir);
    return dir;
}

inline sead::Vector3f position(const void* player, f32 height) {
    return {fieldAt<be<f32>>(player, 0x1238u), fieldAt<be<f32>>(player, 0x123cu) + height,
            fieldAt<be<f32>>(player, 0x1240u)};
}

inline sead::Vector3f offset(const sead::Vector3f& origin, const sead::Vector3f& direction,
                             f32 scale) {
    const f32 dx = direction.x * scale;
    const f32 dy = direction.y * scale;
    const f32 dz = direction.z * scale;
    return {origin.x + dx, origin.y + dy, origin.z + dz};
}

inline u32 surfaceYaw(f32 x, f32 z) {
    const auto atanIndex = [](f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); };
    if (z == 0.0f && x == 0.0f)
        return 0u;
    if (z < 0.0f) {
        if (x < 0.0f)
            return z > x ? 0xc0000000u - atanIndex(z / x) : 0x80000000u + atanIndex(x / z);
        return -z < x ? 0x40000000u + atanIndex(-(z / x)) : 0x80000000u - atanIndex(-(x / z));
    }
    if (x < 0.0f)
        return z < -x ? 0xc0000000u + atanIndex(-(z / x)) : 0u - atanIndex(-(x / z));
    return z < x ? 0x40000000u - atanIndex(z / x) : atanIndex(x / z);
}

inline bool findLadder(const ksys::act::ai::Ai& ai, Ray& ray, const sead::Vector3f& start,
                       const sead::Vector3f& end) {
    botw::abi::call<void>(0x034c9a98u, ray.query());
    botw::abi::call<void>(0x02e37fa4u, ray.query());
    if (!ray.cast(start, end))
        return false;

    botw::GuestLocal<sead::Vector3f> normal;
    botw::abi::call<void>(0x02e382a0u, ray.query(),
                          &fieldAt<sead::Vector3f>(rawPtr(ai.mActor), 0x1b88u));
    botw::abi::call<void>(0x02e382a4u, ray.query(), normal.ptr());
    void* player = rawPtr(ai.mActor);
    fieldAt<be<u32>>(player, 0x16b0u) = surfaceYaw(normal->x, normal->z);
    if (ray.material() != 4u)
        return false;
    fieldAt<u8>(rawPtr(ai.mActor), 0x16e8u) = 4;
    botw::GuestLocal<sead::Vector3f> a;
    botw::GuestLocal<sead::Vector3f> b;
    botw::GuestLocal<sead::Vector3f> c;
    botw::abi::call<void>(0x034ca260u, ray.query(), a.ptr(), b.ptr(), c.ptr());
    botw::abi::call<void>(0x02d8d7a8u, rawPtr(ai.mActor), a.ptr(), b.ptr(), c.ptr());
    player = rawPtr(ai.mActor);
    fieldAt<be<u32>>(player, 0x1b88u) = fieldAt<be<u32>>(player, 0x1cfcu);
    player = rawPtr(ai.mActor);
    fieldAt<be<u32>>(player, 0x1b90u) = fieldAt<be<u32>>(player, 0x1d04u);
    return true;
}

} // namespace uking::ai::traversal
