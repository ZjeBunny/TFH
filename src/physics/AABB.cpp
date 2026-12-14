#include "AABB.hpp"
#include <raymath.h>
#include <cmath>
#include <array>
#include <cstddef>

namespace tfh::physics::aabb{
    static bool IsFinite(Vector3 v) noexcept{
        return std::isfinite(v.x) && std::isfinite(v.z) && std::isfinite(v.y);
    }

    Vector3 GetSize(const BoundingBox& bounds) noexcept{
        return Vector3Subtract(bounds.max, bounds.min);
    }

    Vector3 GetCenter(const BoundingBox& bounds) noexcept{
        return Vector3Scale(Vector3Add(bounds.min, bounds.max), 0.5f);
    }

    Vector3 GetHalfExtents(const BoundingBox& bounds) noexcept{
        return Vector3Scale(Vector3Subtract(bounds.max, bounds.min), 0.5f);
    }

    BoundingBox FromCenterAndSize(Vector3 center, Vector3 size) noexcept{
        const Vector3 halfSize = Vector3Scale(size, 0.5f);

        return {Vector3Subtract(center, halfSize), Vector3Add(center, halfSize)};
    }

    BoundingBox Translate(const BoundingBox& bounds, Vector3 offset) noexcept{
        return {Vector3Add(bounds.min, offset), Vector3Add(bounds.max, offset)};
    }

    bool IsValid(const BoundingBox& bounds) noexcept{
        return IsFinite(bounds.min)
                && IsFinite(bounds.max)
                && bounds.min.x <= bounds.max.x
                && bounds.min.y <= bounds.max.y
                && bounds.min.z <= bounds.max.z;
    }

    bool Intersects(const BoundingBox& a, const BoundingBox& b) noexcept{
        return IntersectsXZ(a, b)
        && a.min.y < b.max.y && a.max.y > b.min.y;
    }

    BoundingBox Transform(const BoundingBox& bounds, const Matrix& matrix) noexcept{
        const std::array<Vector3, 8> corners {{
            {bounds.min.x, bounds.min.y, bounds.min.z},
            {bounds.max.x, bounds.min.y, bounds.min.z},
            {bounds.min.x, bounds.max.y, bounds.min.z},
            {bounds.max.x, bounds.max.y, bounds.min.z},
            {bounds.min.x, bounds.min.y, bounds.max.z},
            {bounds.max.x, bounds.min.y, bounds.max.z},
            {bounds.min.x, bounds.max.y, bounds.max.z},
            {bounds.max.x, bounds.max.y, bounds.max.z}
        }};

        const Vector3 point = Vector3Transform(corners[0], matrix);

        Vector3 newMin = point;
        Vector3 newMax = point;

        for(std::size_t i{1}; i < corners.size(); ++i){
            const Vector3 vertex = Vector3Transform(corners[i], matrix);

            newMin = Vector3Min(newMin, vertex);
            newMax = Vector3Max(newMax, vertex);
        }
        
        return BoundingBox{newMin, newMax};
    }
    bool HasVolume(const BoundingBox& bounds) noexcept {
        if(!IsValid(bounds)) return false;

        const Vector3 size = GetSize(bounds);

        return std::isfinite(size.x)
            && std::isfinite(size.y)
            && std::isfinite(size.z)
            && size.x > 0.0f
            && size.y > 0.0f
            && size.z > 0.0f;
    }

    bool IntersectsXZ(const BoundingBox& a, const BoundingBox& b) noexcept{
        return a.min.x < b.max.x && a.max.x > b.min.x 
        && a.min.z < b.max.z && a.max.z > b.min.z;
    }
}  
