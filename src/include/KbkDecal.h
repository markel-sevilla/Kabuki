/*
 * @file    KbkDecal.h
 * @brief   Decal transform, volume, and texture wrapper
 *
 * @details  Stores the model-to-world matrix and the owned mesh/texture
 *           resources used to represent a decal in the rendering system.
 *
 * @author  Markel Sevilla
 * @date    2026-12-08
 * @version 1.0
 */

#ifndef HH_KBKDECAL
#define HH_KBKDECAL

#include <memory>
#include <glm/mat4x4.hpp>

#include "KbkMesh.h"
#include "KbkTexture.h"

namespace Graphics
{
    class KDecal
    {
    public:
        KDecal() = default;
        ~KDecal() = default;

        /**
         * @brief: set the decal model-to-world matrix
         * @param[in] m2w: model-to-world transform
         * @return: void
         */
        void setM2W(const glm::mat4& m2w);

        /**
         * @brief: get the decal model-to-world matrix
         * @return: const glm::mat4&
         */
        const glm::mat4& getM2W() const;

        /**
         * @brief: set the mesh that defines the decal volume
         * @param[in] volume: owned decal volume mesh
         * @return: void
         */
        void setVolume(KMesh* volume);

        /**
         * @brief: get the decal volume mesh
         * @return: KMesh*
         */
        KMesh* getVolume() const;

        /**
         * @brief: set the diffuse and normal decal texture resource
         * @param[in] texture: owned decal texture
         * @return: void
         */
        void setTexture(KTexture* texture);

        /**
         * @brief: get the decal texture resource
         * @return: KTexture*
         */
        KTexture* getTexture() const;

    private:
        glm::mat4 m2w_{1.0f};
        std::unique_ptr<KMesh> volume_;
        std::unique_ptr<KTexture> texture_;
    };
}

#endif
