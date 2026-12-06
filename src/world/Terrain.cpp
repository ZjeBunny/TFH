#include "Terrain.hpp"
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <new>
#include <raymath.h>

namespace tfh::world{

    static Vector3 GetVertex(const Mesh& mesh, int index){
        return {
            mesh.vertices[index * 3],
            mesh.vertices[index * 3 + 1], 
            mesh.vertices[index * 3 + 2]
        };
    }
    static void AddNormal(Mesh& mesh, int index, Vector3 normal){
        mesh.normals[index * 3]    += normal.x;
        mesh.normals[index * 3 + 1]+= normal.y;
        mesh.normals[index * 3 + 2]+= normal.z;

    }

    Terrain::Terrain(const TerrainConfig& config) : m_config{config}{

        if(m_config.resolution < 1 || m_config.resolution > 255){
        throw std::invalid_argument("Invalid terrain resolution");
        }

        if(m_config.width <= 0.0f || m_config.depth <= 0.0f){
            throw std::invalid_argument("Invalid terrain dimensions");
        }

        if(!std::isfinite(m_config.width) || !std::isfinite(m_config.depth) || !std::isfinite(m_config.amplitude) || !std::isfinite(m_config.frequency)){
            throw std::invalid_argument("Invalid terrain parameters");
        }

        Generate();
    }

    Terrain::~Terrain() noexcept{
        if (m_loaded){
            UnloadModel(m_model);
        }
    }

    float Terrain::GetHeight(float x, float z) const noexcept{
        return m_config.amplitude*std::sin(x * m_config.frequency)*std::cos(z * m_config.frequency);
    }

    const Model& Terrain::GetModel() const noexcept{
        return m_model;
    }

    bool Terrain::IsValid() const noexcept{
        return m_loaded;
    }

    void Terrain::Generate(){
        Mesh mesh{};

        const int resolution = m_config.resolution;
        const int stride =  resolution + 1;

        mesh.vertexCount = stride * stride;
        mesh.triangleCount = 2 * resolution * resolution;

        mesh.vertices = static_cast<float*>(MemAlloc(mesh.vertexCount * 3 * sizeof(float)));
        mesh.normals = static_cast<float*>(MemAlloc(mesh.vertexCount * 3 * sizeof(float)));
        mesh.texcoords = static_cast<float*>(MemAlloc(mesh.vertexCount * 2 * sizeof(float)));
        mesh.indices = static_cast<unsigned short*>(MemAlloc(mesh.triangleCount * 3 * sizeof(unsigned short)));

        if(!mesh.vertices || !mesh.normals || !mesh.texcoords || !mesh.indices){
            MemFree(mesh.vertices);
            MemFree(mesh.normals);
            MemFree(mesh.texcoords);
            MemFree(mesh.indices);

            throw std::bad_alloc{};
        }

        const float stepX = m_config.width / resolution;
        const float stepZ = m_config.depth / resolution;

        for(int z{}; z <= resolution; ++z){
            for(int x{}; x <= resolution; ++x){
                const int index = z * stride + x;

                float posX = x * stepX - (m_config.width / 2);
                float posZ = z * stepZ - (m_config.depth / 2);
                float posY = GetHeight(posX, posZ);

                mesh.vertices[index * 3]     = posX;
                mesh.vertices[index * 3 + 1] = posY;
                mesh.vertices[index * 3 + 2] = posZ;

                const float u = static_cast<float>(x) / resolution;
                const float v = static_cast<float>(z) / resolution;

                mesh.texcoords[index * 2] = u;
                mesh.texcoords[index * 2 + 1] = v;
            }
        }

        int indexOffset = 0;
        for(int z{}; z < resolution; ++z){
            for(int x{}; x < resolution; ++x){
                const int a = z * stride + x;
                const int b = a + 1;
                const int c = a + stride;
                const int d = a + stride + 1;

                mesh.indices[indexOffset++] = static_cast<unsigned short>(a);
                mesh.indices[indexOffset++] = static_cast<unsigned short>(d);
                mesh.indices[indexOffset++] = static_cast<unsigned short>(b);
                mesh.indices[indexOffset++] = static_cast<unsigned short>(a);
                mesh.indices[indexOffset++] = static_cast<unsigned short>(c);
                mesh.indices[indexOffset++] = static_cast<unsigned short>(d);

            }
        }  

        std::fill_n(mesh.normals, mesh.vertexCount * 3, 0.0f);

        for(int i{}; i < mesh.triangleCount; ++i){
            const int ia = mesh.indices[i * 3];
            const int ib = mesh.indices[i * 3 + 1];
            const int ic = mesh.indices[i * 3 + 2];

            const Vector3 a = GetVertex(mesh, ia);
            const Vector3 b = GetVertex(mesh, ib);
            const Vector3 c = GetVertex(mesh, ic);

            Vector3 edge1 = Vector3Subtract(b, a);
            Vector3 edge2 = Vector3Subtract(c, a);

            Vector3 normal {
                .x = (edge1.y * edge2.z) - (edge1.z * edge2.y),
                .y = (edge1.z * edge2.x) - (edge1.x * edge2.z),
                .z = (edge1.x * edge2.y) - (edge1.y * edge2.x)
            };
            
            AddNormal(mesh, ia, normal);
            AddNormal(mesh, ib, normal);
            AddNormal(mesh, ic, normal);
        }

        for(int i = 0; i < mesh.vertexCount; ++i){
            Vector3 normal{
                mesh.normals[i * 3],
                mesh.normals[i * 3 + 1], 
                mesh.normals[i * 3 + 2]
            };

            normal = Vector3Normalize(normal);

            mesh.normals[i * 3] = normal.x;
            mesh.normals[i * 3 + 1] = normal.y;
            mesh.normals[i * 3 + 2] = normal.z;
        }
        
        UploadMesh(&mesh, false);

        m_model = LoadModelFromMesh(mesh);
        m_loaded = IsModelValid(m_model);

        if(!m_loaded){
            UnloadModel(m_model);
            m_model = {};
            throw std::runtime_error("Failed to generate terrain model");
        }
    }
}