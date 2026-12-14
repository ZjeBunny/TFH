#pragma once
#include <raylib.h>

namespace tfh::physics::aabb{

    [[nodiscard]] Vector3 GetSize(const BoundingBox& bounds) noexcept;
    [[nodiscard]] Vector3 GetCenter(const BoundingBox& bounds) noexcept;
    [[nodiscard]] Vector3 GetHalfExtents(const BoundingBox& bounds) noexcept;
    [[nodiscard]] BoundingBox FromCenterAndSize(Vector3 center, Vector3 size) noexcept;
    [[nodiscard]] BoundingBox Translate(const BoundingBox& bounds, Vector3 offset) noexcept;
    [[nodiscard]] bool IsValid(const BoundingBox& bounds) noexcept;
    [[nodiscard]] bool Intersects(const BoundingBox& a, const BoundingBox& b) noexcept;
    [[nodiscard]] BoundingBox Transform(const BoundingBox& bounds, const Matrix& matrix) noexcept;
    [[nodiscard]] bool HasVolume(const BoundingBox& bounds) noexcept;
    [[nodiscard]] bool IntersectsXZ(const BoundingBox& a, const BoundingBox& b) noexcept;

}