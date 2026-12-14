#pragma once 
#include "core/Config.hpp"

namespace tfh::world{
    using TerrainConfig = config::world::terrain::TerrainConfig;

    class Terrain final {
        public:
            explicit Terrain(const TerrainConfig& config);
            ~Terrain() noexcept;

            Terrain(const Terrain&) = delete;
            Terrain& operator=(const Terrain&) = delete;

            [[nodiscard]] float GetHeight(float x, float z) const noexcept;
            [[nodiscard]] const Model& GetModel() const noexcept;
            [[nodiscard]] bool IsValid() const noexcept;
            [[nodiscard]] bool Contains(float x, float z) const noexcept;
            [[nodiscard]] float GetWidth() const noexcept;
            [[nodiscard]] float GetDepth() const noexcept;

        private:
            void Generate();

            [[nodiscard]] float CalculateHeight(float x, float z) const noexcept;
            [[nodiscard]] float GetVertexHeight(int x, int z) const noexcept;
            
            TerrainConfig m_config;
            Model m_model{};
            bool m_loaded{false};
    };
} 