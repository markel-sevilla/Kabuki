#include "KbkLight.h"
#include "Log.h"

namespace Graphics
{
    // ---------------------------------------------------------------
    // KLight
    // ---------------------------------------------------------------

    void KLight::setColor(const glm::vec4& color)
    {
        color_ = color;
    }

    const glm::vec4& KLight::getColor() const
    {
        return color_;
    }

    const KLightType& KLight::getType() const
    {
        return type_;
    }

    // ---------------------------------------------------------------
    // KPointLight
    // ---------------------------------------------------------------

    void KPointLight::setPosition(const glm::vec3& pos)
    {
        position_ = pos;
    }

    const glm::vec3& KPointLight::getPosition() const
    {
        return position_;
    }

    void KPointLight::setMovementRadius(float movementRadius)
    {
        movementRadius_ = movementRadius;
    }

    float KPointLight::getMovementRadius() const
    {
        return movementRadius_;
    }

    void KPointLight::setMotionAngle(float motionAngle)
    {
        motionAngle_ = motionAngle;
    }

    float KPointLight::getMotionAngle() const
    {
        return motionAngle_;
    }

    void KPointLight::setSphere(KMesh* sphere)
    {
        sphere_ = std::unique_ptr<KMesh>(sphere);
    }

    KMesh* KPointLight::getSphere() const
    {
        return sphere_.get();
    }

    void KPointLight::setRadius(float radius)
    {
        radius_ = radius;
    }

    float KPointLight::getRadius() const
    {
        return radius_;
    }

    void KDirLight::setDirection(const glm::vec3& dir )
    {
        direction_ = dir;
    }

    const glm::vec3& KDirLight::getDirection() const
    {
        return direction_;
    }

    void KDirLight::setColor(const glm::vec3& col )
    {
        color_ = col;
    }

    const glm::vec3& KDirLight::getColor() const
    {
        return color_;
    }

    void KDirLight::setOrthogonalMtx(const glm::mat4& mat, unsigned pos) const
    {
        if(pos < 3 && pos >= 0)
            orthogonals_[pos] = mat;
        else
            LOG_ERROR("Position for the matrix in dir light was wrong!");
    }

    const glm::mat4& KDirLight::getOrthogonalMtx(unsigned pos) const
    {
        if(pos < 3 && pos >= 0)
            return orthogonals_[pos];
        else
            LOG_ERROR("Position for the matrix in dir light was wrong!");        
    }
    
    void KDirLight::setSplitPlane(float split, unsigned pos) const
    {
        if(pos < 3 && pos >= 0)
            splitPlaneZ_[pos] = split;
        else
            LOG_ERROR("Position for the plane in dir light was wrong!");        
    }

    float KDirLight::getSplitPlane(unsigned pos) const
    {
        if(pos < 3 && pos >= 0)
            return splitPlaneZ_[pos];
        else
            return -1;
    }

    float KDirLight::getOccluderDistance() const
    {
        return occluderDistance_;
    }

    float KDirLight::getLambdaSplit() const
    {
        return splitLambda_;
    }

    float KDirLight::getBlendArea() const
    {
        return blendArea_;
    }

    glm::mat4 KDirLight::computeLighView() const
	{
		glm::vec3 right = glm::normalize(glm::cross(direction_, glm::vec3(0, 1, 0)));
		glm::vec3 up = glm::normalize(glm::cross(right, direction_));
		return glm::lookAt(glm::vec3(0), direction_, up);
	}
}