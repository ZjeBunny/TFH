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

        private:
            void Generate();
            
            TerrainConfig m_config;
            Model m_model{};
            bool m_loaded{false};
    };
} 