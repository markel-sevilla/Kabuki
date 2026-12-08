/**
 * @file    KbkDecal.cpp
 * @brief   Decal transform, volume, and texture implementation
 *
 * @details  Implements the small data wrapper used by the decal system.
 *
 * @author  Markel Sevilla
 * @date    2026-12-08
 * @version 1.0
 */

#include "KbkDecal.h"

namespace Graphics
{
    void KDecal::setM2W(const glm::mat4& m2w)
    {
        m2w_ = m2w;
    }

    const glm::mat4& KDecal::getM2W() const
    {
        return m2w_;
    }

    void KDecal::setVolume(KMesh* volume)
    {
        volume_ = std::unique_ptr<KMesh>(volume);
    }

    KMesh* KDecal::getVolume() const
    {
        return volume_.get();
    }

    void KDecal::setTexture(KTexture* texture)
    {
        texture_ = std::unique_ptr<KTexture>(texture);
    }

    KTexture* KDecal::getTexture() const
    {
        return texture_.get();
    }
}
