#include "botw/abi.h"
#include "botw/globals.h"
#include "math/seadVector.h"

#include <algorithm>
#include <cmath>

namespace uking::player {
namespace {

struct PlayerMovementParams {
    BOTW_PAD(0x0, 0x30c);
    be<f32> depthPenalty;
    BOTW_PAD(0x310, 0xc);
    be<f32> depthThreshold;
};
BOTW_CHECK_SIZE(PlayerMovementParams, 0x320);
BOTW_CHECK_OFFSET(PlayerMovementParams, depthPenalty, 0x30c);
BOTW_CHECK_OFFSET(PlayerMovementParams, depthThreshold, 0x31c);

struct MovementParamTable {
    BOTW_PAD(0x0, 0x240);
    be<u32> count;
    gptr<gptr<PlayerMovementParams>> entries;

    const PlayerMovementParams& player() const {
        constexpr u32 kPlayerIndex = 21;
        return *entries[count > kPlayerIndex ? kPlayerIndex : 0];
    }
};
BOTW_CHECK_SIZE(MovementParamTable, 0x248);
BOTW_CHECK_OFFSET(MovementParamTable, entries, 0x244);

struct MovementResources {
    BOTW_PAD(0x0, 0x78);
    gptr<MovementParamTable> params;
};
BOTW_CHECK_SIZE(MovementResources, 0x7c);
BOTW_CHECK_OFFSET(MovementResources, params, 0x78);

struct PlayerMovement {
    BOTW_PAD(0x0, 0x39c);
    gptr<MovementResources> resources;
    BOTW_PAD(0x3a0, 0x83c - 0x3a0);
    be<u32> flags83c;
    be<u32> flags840;
    be<u32> flags844;
    be<u32> flags848;
    BOTW_PAD(0x84c, 0x8ec - 0x84c);
    be<u32> groundFlags;
    BOTW_PAD(0x8f0, 0x1238 - 0x8f0);
    sead::Vector3f position;
    BOTW_PAD(0x1244, 0x18c8 - 0x1244);
    sead::Vector3f groundNormal;
    BOTW_PAD(0x18d4, 0x1ac4 - 0x18d4);
    be<f32> inputMagnitude;
    BOTW_PAD(0x1ac8, 0x14);
    be<f32> groundOffset;
    BOTW_PAD(0x1ae0, 4);
    be<f32> speed;
    be<f32> previousSpeed;
    BOTW_PAD(0x1aec, 4);
    be<f32> speedLimit;
    BOTW_PAD(0x1af4, 8);
    be<f32> surfaceHeight;

    bool isGrounded() const { return (groundFlags & 1u) != 0; }

    u32 raycastGround(const sead::Vector3f* start, const sead::Vector3f* end, sead::Vector3f* hit,
                      sead::Vector3f* normal) const {
        return botw::abi::tail_call<u32>(0x02b678a8, start, end, hit, normal, nullptr, 0.0f);
    }

    bool isNearlyStopped() const {
        return std::abs(static_cast<f32>(speed)) < botw::global_at<be<f32>, 0x101e589c>();
    }

    void stop() {
        speed = previousSpeed = 0.0f;
        if (void* body = botw::abi::call<void*>(0x037966a8, this))
            botw::abi::call<void>(0x0344ae90, body,
                                  botw::global_ptr_at<sead::Vector3f, 0x10549dd0>());
    }

    PlayerMovement* clearGroundContact() {
        flags83c &= ~(1u << 22);
        flags840 &= ~0x4001au;
        flags844 &= ~(1u << 11);
        flags848 &= ~(1u << 12);
        groundNormal.x = groundNormal.y = groundOffset = botw::global_at<be<f32>, 0x101e72e4>();
        groundNormal.z = botw::global_at<be<f32>, 0x101e732c>();
        return this;
    }

    u32 classifyTurn(const be<u32>* angle, const be<u32>* threshold) const {
        constexpr s64 kHalfTurn = 0x80000000;
        const auto distance = [](s64 delta) { return botw::abi::call<s64>(0x037cd5bc, delta); };
        const s64 deviation = distance(*angle);
        const s64 forward = distance(*threshold);
        const s64 backward = distance(*threshold - kHalfTurn);
        if (deviation > backward)
            return 1;
        if (deviation < forward)
            return 0;
        return *angle < kHalfTurn ? 2 : 3;
    }

    void updateSpeed(f32 acceleration, f32 deceleration) {
        f32 limit = speedLimit;
        if ((flags83c & 2u) == 0)
            limit = limit * inputMagnitude * inputMagnitude;
        if (isGrounded() && surfaceHeight > position.y) {
            const auto& params = resources->params->player();
            const f32 excess = (surfaceHeight - position.y) - params.depthThreshold;
            if (excess > 0.0f) {
                const f32 range = botw::global_at<be<f32>, 0x101e54ec>() - params.depthThreshold;
                limit *= std::min(
                    1.0f, -std::fma(static_cast<f32>(params.depthPenalty), excess / range, -1.0f));
            }
        }

        struct SpeedChange {
            be<f32> limit;
            be<f32> acceleration;
            be<f32> target;
        };
        BOTW_CHECK_SIZE(SpeedChange, 0xc);
        botw::GuestLocal<SpeedChange> change;
        change->limit = limit;
        if (speed > limit || limit == 0.0f) {
            deceleration = std::min(std::abs(speed - limit), deceleration);
            change->target = limit;
        } else if (acceleration != 0.0f) {
            change->acceleration = acceleration;
            botw::abi::call<void>(0x03794060, &speed, &change->acceleration);
            botw::abi::call<void>(0x037941a4, &speed, &change->limit);
            return;
        }
        botw::abi::call<void>(0x037945e8, &speed, &change->target, deceleration);
    }
};
BOTW_CHECK_SIZE(PlayerMovement, 0x1b00);
BOTW_CHECK_OFFSET(PlayerMovement, resources, 0x39c);
BOTW_CHECK_OFFSET(PlayerMovement, flags83c, 0x83c);
BOTW_CHECK_OFFSET(PlayerMovement, groundFlags, 0x8ec);
BOTW_CHECK_OFFSET(PlayerMovement, position, 0x1238);
BOTW_CHECK_OFFSET(PlayerMovement, groundNormal, 0x18c8);
BOTW_CHECK_OFFSET(PlayerMovement, inputMagnitude, 0x1ac4);
BOTW_CHECK_OFFSET(PlayerMovement, groundOffset, 0x1adc);
BOTW_CHECK_OFFSET(PlayerMovement, speed, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerMovement, previousSpeed, 0x1ae8);
BOTW_CHECK_OFFSET(PlayerMovement, speedLimit, 0x1af0);
BOTW_CHECK_OFFSET(PlayerMovement, surfaceHeight, 0x1afc);

BOTW_EXPORT(0x02d69ce8, &PlayerMovement::isNearlyStopped);
BOTW_EXPORT(0x02d69d08, &PlayerMovement::stop);
BOTW_EXPORT(0x02d69d4c, &PlayerMovement::classifyTurn);
BOTW_EXPORT(0x02d69ed8, &PlayerMovement::updateSpeed);
BOTW_EXPORT(0x02d82148, &PlayerMovement::isGrounded);
BOTW_EXPORT(0x02d85374, &PlayerMovement::raycastGround);
BOTW_EXPORT(0x02d85874, &PlayerMovement::clearGroundContact);
} // namespace
} // namespace uking::player
