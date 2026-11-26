#ifndef HH_KBKLIGHT
#define HH_KBKLIGHT

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include <memory>
#include "KbkMesh.h"

namespace Graphics
{
    enum class KLightType {

        Point,
        Directional,
        Spotlight
    };

    class KLight
    {
    public:
        KLight() = default;
        virtual ~KLight() = default;

        /**
         * @brief: set light color (specular will always be white)
         * @param[in] color: color to set (RGBA)
         * @return: void
         */
        void setColor(const glm::vec4& color);

        /**
         * @brief: get light color
         * @return: current color (RGBA)
         */
        const glm::vec4& getColor() const;

        /**
         * @brief: get light type
         * @return: type of the light
         */
        const KLightType& getType() const;

    protected:
        KLightType type_;
        glm::vec4 color_{1.0f};   // color of the light (specular will always be white)
    };

    class KPointLight : public KLight
    {
    public:
        KPointLight()
        {
            KLight::type_ = KLightType::Point; 
        }

        ~KPointLight() override = default;

        /** @brief: set light position */
        void setPosition(const glm::vec3& pos);

        /** @brief: get light position */
        const glm::vec3& getPosition() const;

        /** @brief: set the radius of the circular movement */
        void setMovementRadius(float movementRadius);

        /** @brief: get the radius of the circular movement */
        float getMovementRadius() const;

        /** @brief: set the current motion angle */
        void setMotionAngle(float motionAngle);

        /** @brief: get the current motion angle */
        float getMotionAngle() const;

        /** @brief: set the mesh used to represent the light (not owned) */
        void setSphere(KMesh* sphere);

        /** @brief: get the mesh used to represent the light */
        KMesh* getSphere() const;

        /** @brief: set the radius of the reach of the light */
        void setRadius(float radius);

        /** @brief: get the radius of the reach of the light */
        float getRadius() const;

    private:
        glm::vec3 position_{0.0f};   // position of the light
        float movementRadius_ = 0.0f;
        float motionAngle_    = 0.0f;
        std::unique_ptr<KMesh> sphere_;
        float radius_         = 1.0f;   // radius of the reach of the light
    };

    class KDirLight : public KLight
    {
    public:
        KDirLight() : splitLambda_(0.5), 
                      occluderDistance_(50), 
                      blendArea_(30)
        {
            KLight::type_ = KLightType::Directional; 
        }

        ~KDirLight() override = default;

        /** @brief: set light position */
        void setDirection(const glm::vec3& pos);

        /** @brief: get light position */
        const glm::vec3& getDirection() const;

        /** @brief: set light position */
        void setColor(const glm::vec3& col);

        /** @brief: get light position */
        const glm::vec3& getColor() const;

        /** @brief: set light ortho matrix */
        void setOrthogonalMtx(const glm::mat4& mat, unsigned pos) const;

        /** @brief: get light ortho matrix */
        const glm::mat4& getOrthogonalMtx(unsigned pos) const;

        /** @brief: set light split plane */
        void setSplitPlane(float split, unsigned pos) const;

        /** @brief: get light split plane */
        float getSplitPlane(unsigned pos) const;

        /** @brief: get light occluder distance */
        float getOccluderDistance() const;

        /** @brief: get light lambda split */
        float getLambdaSplit() const;

        /** @brief: get light blend area */
        float getBlendArea() const;

        /** @brief: compute the light view matrix */
        glm::mat4 computeLighView() const;

    private:
        mutable glm::mat4 orthogonals_[3];
        mutable float splitPlaneZ_[3];
		mutable float splitLambda_ = 0.5;
	    float occluderDistance_ = 50.0f;
	    float blendArea_ = 30.0f;
        glm::vec3 direction_{0.0f};   // position of the light
        glm::vec3 color_{0.0f};   // position of the light
    };
}

#endif // HH_KBKLIGHT