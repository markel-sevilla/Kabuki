/**
 * @file    Staee.h
 * @brief   Simple OpenGL pipeline wrap up class 
 *
 * @details  Pipeline class that implements the abstraction for a unit stage
 *          
 *
 * @author  Markel Sevilla
 * @date    2026-07-25
 * @version 1.0
 */


#include "KbkPass.h"
#include "KbkRenderer.h"
#include "KbkShader.h"
#include "Log.h"
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/transform.hpp"

namespace Graphics
{
    std::unique_ptr<KPass> KPass::createPass(KRenderer* renderer, const char* vPath, const char* fPath, PassType type)
    {
        switch(type)
        {
            case PassType::GPass: // create the GPass with its shader
                return std::unique_ptr<KPass>(static_cast<KPass*>(new GPass(renderer, new KShader(vPath, fPath))));
            
            case PassType::AmbientPass: // create the Ambient Pass with its shader
                return std::unique_ptr<KPass>(static_cast<KPass*>(new AmbientPass(renderer, new KShader(vPath, fPath))));
            
            case PassType::LightingPass: // create the Lighting with its shader
                return std::unique_ptr<KPass>(static_cast<KPass*>(new LightingPass(renderer, new KShader(vPath, fPath))));

            case PassType::DirLightPass:
                return std::unique_ptr<KPass>(static_cast<KPass*>(new DirLightPass(renderer, new KShader(vPath, fPath))));

			case PassType::DisplayPass: // create the Display Pass with its shader
                return std::unique_ptr<KPass>(static_cast<KPass*>(new DisplayPass(renderer, new KShader(vPath, fPath))));

			case PassType::ShadowPass: // create the Shaodw Pass with its shader
                return std::unique_ptr<KPass>(static_cast<KPass*>(new ShadowPass(renderer, new KShader(vPath, fPath))));

			case PassType::ShadowMapDrawPass: // create the Shaodw Pass with its shader
                return std::unique_ptr<KPass>(static_cast<KPass*>(new ShadowMapDrawPass(renderer, new KShader(vPath, fPath))));
            
            default:
                return nullptr;
        }
    }

    KPass::KPass( KRenderer* renderer, KShader* shader ) : owner_(renderer), shader_(std::unique_ptr<KShader>(shader))
    {
    }

	KPass::~KPass()
	{
		buffers_.clear();
		owner_ = nullptr;
	}

	void KPass::renderQuad() const
	{
		glBindVertexArray(owner_->getQuadHandle());
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		glBindVertexArray(0);
	}

    GPass::GPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
    {
        LOG_TRACE("Geometry Pass was succesfully created");
    }
   
    void GPass::execute(const glm::mat4& view, const glm::mat4& proj) const
    {
        auto& buffer = buffers_.at("GBuffer");
        bindFrameBuffer(buffer->getHandle(), true);

        shader_->Use();
	
	    for (auto& mesh : getMeshes())
	    {
	    	glBindVertexArray(mesh->getVAO());
        
	    	for (size_t i = 0; i < mesh->getM2Ws().size(); i++)
	    	{
            
	    			shader_->SetUniform("avgNormals", /*useAvgNormals*/false);

	    			//pass the matrices
	    			shader_->SetUniform("model", mesh->getM2Ws().at(i));
	    			shader_->SetUniform("proj", proj);
	    			shader_->SetUniform("view", view);
            
	    			if (mesh->getTexture())
	    			{
	    				glActiveTexture(GL_TEXTURE0); // Diffuse
	    				shader_->SetUniform("baseTexture", 0);
	    				glBindTexture(GL_TEXTURE_2D, mesh->getTexture()->getBaseID());
                    
	    				glActiveTexture(GL_TEXTURE1); // Normal map
	    				shader_->SetUniform("normalMap", 1);
	    				glBindTexture(GL_TEXTURE_2D, mesh->getTexture()->getNormalID());
                    
	    				glActiveTexture(GL_TEXTURE2); //specular Texture
	    				shader_->SetUniform("specularTex", 2);
	    				glBindTexture(GL_TEXTURE_2D, mesh->getTexture()->getMetallicID());
	    			}
                
	    		glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh->getIndices().size()), GL_UNSIGNED_INT, (void*)0);
	    	}
        
	    }
    
	    //go back to default
	    glActiveTexture(GL_TEXTURE0);
	    glBindVertexArray(0);
	    glUseProgram(0);
    }

    AmbientPass::AmbientPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
    {
        LOG_TRACE("Ambient Pass was succesfully created");
    }
   
    void AmbientPass::execute(const glm::mat4& view, const glm::mat4& proj) const
    {
        bindFrameBuffer(buffers_.at("Pixel")->getHandle(), true);

        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);

        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);

	    shader_->Use();

	    glActiveTexture(GL_TEXTURE0);
	    shader_->SetUniform("diffuseTex", 0);
	    glBindTexture(GL_TEXTURE_2D, buffers_.at("GBuffer")->getAttachmentHandle(GLAttachmentKey::Diffuse));

	    shader_->SetUniform("occlussion", false);
        
	    // if (!bilateralFilter)
	    // {
	    // 	glActiveTexture(GL_TEXTURE1);
	    // 	shader->SetUniform("ambientMask", 1);
	    // 	glBindTexture(GL_TEXTURE_2D, ambientOclussionMask);
	    // }
	    // else
	    // {
	    // 	glActiveTexture(GL_TEXTURE1);
	    // 	shader->SetUniform("ambientMask", 1);
	    // 	glBindTexture(GL_TEXTURE_2D, bilateralFilteredImage);
	    // }
    

	    shader_->SetUniform("ambient", 0.25f);

	    renderQuad();

        glDisable(GL_BLEND);
        glDepthMask(GL_TRUE);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

	    glBindVertexArray(0);
	    glUseProgram(0);
    }

    LightingPass::LightingPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
    {
        LOG_TRACE("Lighting Pass was succesfully created");
    }
   

    void LightingPass::execute(const glm::mat4& view, const glm::mat4& proj) const
    {
        auto& buffer = buffers_.at("GBuffer");
        auto& pixel = buffers_.at("Pixel");

        glBindFramebuffer(GL_READ_FRAMEBUFFER, buffer->getHandle());
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, pixel->getHandle());
        glBlitFramebuffer(
            0, 0, owner_->getWidth(), owner_->getHeight(),
            0, 0, owner_->getWidth(), owner_->getHeight(),
            GL_DEPTH_BUFFER_BIT, GL_NEAREST
        );

        glBindFramebuffer(GL_FRAMEBUFFER, pixel->getHandle());

		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);

		// Disable depth writes
	    glDepthMask(GL_FALSE);
	    glDepthFunc(GL_GREATER);

	    // Enable face culling
	    glEnable(GL_CULL_FACE);

	    glCullFace(GL_FRONT); // to draw second pass draw again front faces
        
	    shader_->Use();
        
	    //activate the textures of the g buffer
	    glActiveTexture(GL_TEXTURE0);
	    shader_->SetUniform("posTex", 0);
	    glBindTexture(GL_TEXTURE_2D, buffer->getAttachmentHandle(GLAttachmentKey::Position));
        
	    glActiveTexture(GL_TEXTURE1);
	    shader_->SetUniform("normalTex", 1);
	    glBindTexture(GL_TEXTURE_2D, buffer->getAttachmentHandle(GLAttachmentKey::Normal));
        
	    glActiveTexture(GL_TEXTURE2);
	    shader_->SetUniform("diffuseTex", 2);
	    glBindTexture(GL_TEXTURE_2D, buffer->getAttachmentHandle(GLAttachmentKey::Diffuse));
        
	    //do the light pass
	    for (int i = 0; i < getLights().size(); i++)
	    {
			
			auto light = getLights().at(i)->getType() == KLightType::Point ? 
						 static_cast<KPointLight*>(getLights().at(i).get()) : nullptr;
			
			if(light == nullptr)
				continue;

	    	glBindVertexArray(light->getSphere()->getVAO());

	    	//create the m2w for the sphere of the light
	    	glm::mat4 m2w = glm::translate(glm::mat4(1), glm::vec3(glm::translate(glm::mat4(1), glm::vec3(light->getMovementRadius() * sin(light->getMotionAngle()))) * glm::vec4(light->getPosition(), 1))) 
	    		          * glm::scale(glm::mat4(1), glm::vec3(2.1f * light->getRadius()));

	    	////pass the matrices
	    	shader_->SetUniform("proj", proj);
	    	shader_->SetUniform("model", m2w);
	    	shader_->SetUniform("view", view);

	    	//we pass the light properties
	    	shader_->SetUniform("light.pos", glm::vec3(view 
	    		                          * glm::translate(glm::mat4(1), glm::vec3(light->getMovementRadius() * sin(light->getMotionAngle()))) 
	    		                          * glm::vec4(light->getPosition(), 1)));

	    	shader_->SetUniform("light.color", glm::vec3(light->getColor()));
	    	shader_->SetUniform("light.radius", light->getRadius() );
	    	shader_->SetUniform("dirLight", false);
            
	    	// we reconstruct the camera position from the view matrix
	    	shader_->SetUniform("viewPos", glm::vec3(glm::inverse(view)[3]));
        
	    	shader_->SetUniform("width", static_cast<float>(owner_->getWidth()));
	    	shader_->SetUniform("height", static_cast<float>(owner_->getHeight()));

	    	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(light->getSphere()->getIndices().size()), GL_UNSIGNED_INT, (void*)0);

	    }

	    //for lighting optimization disable face culling	
	    glCullFace(GL_BACK); // to draw second pass draw again front faces
	    glFrontFace(GL_CCW);

	    glDisable(GL_BLEND);
	    glCullFace(GL_BACK);
	    glFrontFace(GL_CCW);
	    glDepthMask(GL_TRUE);
	    glDepthFunc(GL_LESS);
	    glBindVertexArray(0);
	    glUseProgram(0);
    }

	DisplayPass::DisplayPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
    {
        LOG_TRACE("Display Pass was succesfully created");
    }

	void DisplayPass::execute(const glm::mat4& view, const glm::mat4& proj) const
	{
		blitBuffers(buffers_.at("Pixel")->getHandle(), 0, false);

		auto pixelImage = buffers_.at("Pixel")->getAttachmentHandle(0);

		shader_->Use();
		//shader->SetUniform("bloomActive", mBloom);

		//activate the textures of the semifinalImage
		// glActiveTexture(GL_TEXTURE0);
		// shader->SetUniform("brightTexture", 0);
		// glBindTexture(GL_TEXTURE_2D, bloomedImage[1]);

		//activate the textures of the semifinalImage
		glActiveTexture(GL_TEXTURE0);
		shader_->SetUniform("pixelImage", 0);
		//for pencil render
		
		//glBindTexture(GL_TEXTURE_2D, distortedTexture[2]);
		glBindTexture(GL_TEXTURE_2D, pixelImage);

		renderQuad();

		//go back to default
		glActiveTexture(GL_TEXTURE0);
		glBindVertexArray(0);
		glUseProgram(0);
	}

	ShadowPass::ShadowPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
    {
        LOG_TRACE("Shadow Pass was succesfully created");
    }

	void ShadowPass::execute(const glm::mat4& view, const glm::mat4& proj) const
	{
		auto dirlight = owner_->getDirLight();

		if(dirlight == nullptr)
			return;

		glDepthMask(GL_TRUE);
		// Enable face culling
		glEnable(GL_CULL_FACE);

		glCullFace(GL_FRONT); // to draw second pass draw again front faces
		
		//create the lightview
		glm::mat4 lightView = dirlight->computeLighView();
		
		GLsizei size = 2048;

		float A = proj[2][2];
		float B = proj[3][2];   // column 3, row 2
		float znear = B / (A - 1.0f);
		float zfar  = B / (A + 1.0f);
		float fovy   = 2.0f * atan(1.0f / proj[1][1]);

		for (int i = 0; i < 3; i++)
		{
			glm::vec4 max = glm::vec4{ -FLT_MAX }, min = glm::vec4{ FLT_MAX };
			float pw = (i + 1) / 3.f;
			dirlight->setSplitPlane( dirlight->getLambdaSplit() * (znear * pow((zfar / znear), pw))
				      			 + ( 1 - dirlight->getLambdaSplit() ) * ( znear + ( pw ) * (zfar - znear)) , i);

			float blendedFar = i < 2 ? dirlight->getSplitPlane(i) + dirlight->getBlendArea() : dirlight->getSplitPlane(i);

			//we create a split projection for each cascade
			glm::mat4 splitProj = glm::perspective(fovy, 16 / 9.f, znear, blendedFar);

			znear = dirlight->getSplitPlane(i);

			//iterate through the frustum
			std::vector<glm::vec4> frustum;
			for (int j = 0; j < owner_->getNdcCube().size(); j++)
			{
				//transform to frustum 
				glm::vec4 vertex = glm::inverse(splitProj) * owner_->getNdcCube()[j];

				//transform to light view space
				vertex /= ( vertex.w);
				frustum.push_back(vertex);
			}

			//create the aabb
			for (int j = 0; j < frustum.size(); j++)
			{
				frustum[j] = lightView * glm::inverse(view) * frustum[j];
				max = glm::max(max, frustum[j]);
				min = glm::min(min, frustum[j]);
			}

			float xAxis = max.x - min.x;
			float yAxis = max.y - min.y;

			//coarse one of the axis
			if (xAxis > yAxis)
			{
				max.y += (xAxis - yAxis) / 2.f;
				min.y -= (xAxis - yAxis) / 2.f;
			}
			else
			{
				max.x += (yAxis - xAxis) / 2.f;
				min.x -= (yAxis - xAxis) / 2.f;
			}

			glViewport(0, 0, size , size);
			glClearColor(1.0, 1.0, 1.0, 1.0); // keep it white so it doesn't leak into g-buffer
			glBindFramebuffer(GL_FRAMEBUFFER, buffers_.at("DepthBuffer" + std::to_string(i))->getHandle());
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			//keep the orthogonal matrices
			dirlight->setOrthogonalMtx(glm::ortho(min.x, max.x, min.y, max.y, -max.z - owner_->getDirLight()->getOccluderDistance(), -min.z ), i);
			shader_->Use();

			for (auto& mesh : getMeshes())
			{
				glBindVertexArray(mesh->getVAO());

				for (int i = 0; i < mesh->getM2Ws().size(); i++)
				{
					shader_->SetUniform("model", mesh->getM2Ws()[i]);
					shader_->SetUniform("lightProj", dirlight->getOrthogonalMtx(i));
					shader_->SetUniform("lightView", lightView);

					glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh->getIndices().size()), GL_UNSIGNED_INT, (void*)0);
				}
			}

			size /=2;
		}

		glViewport(0, 0, 1600, 900);

		//go back to default
		glActiveTexture(GL_TEXTURE0);
		glBindVertexArray(0);
		glUseProgram(0);

		// Enable face culling
		//for lighting optimization disable face culling	
		glCullFace(GL_BACK); // to draw second pass draw again front faces
		glFrontFace(GL_CCW);


	}

	DirLightPass::DirLightPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
    {
        LOG_TRACE("DirLight Pass was succesfully created");
    }

	void DirLightPass::execute(const glm::mat4& view, const glm::mat4& proj) const
	{
		auto& gBuffer = buffers_.at("GBuffer");
		auto& pixel = buffers_.at("Pixel");
		auto dirLight = owner_->getDirLight();

		if(dirLight == nullptr)
			return;

		bindFrameBuffer(pixel->getHandle(), false);

		glDisable(GL_DEPTH_TEST);
		glDepthMask(GL_FALSE);
		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);

		shader_->Use();
		shader_->SetUniform("m2w", glm::mat4(1.0f));

		glActiveTexture(GL_TEXTURE0);
		shader_->SetUniform("posTex", 0);
		glBindTexture(GL_TEXTURE_2D, gBuffer->getAttachmentHandle(GLAttachmentKey::Position));

		glActiveTexture(GL_TEXTURE1);
		shader_->SetUniform("normalTex", 1);
		glBindTexture(GL_TEXTURE_2D, gBuffer->getAttachmentHandle(GLAttachmentKey::Normal));

		glActiveTexture(GL_TEXTURE2);
		shader_->SetUniform("diffuseTex", 2);
		glBindTexture(GL_TEXTURE_2D, gBuffer->getAttachmentHandle(GLAttachmentKey::Diffuse));

		for(int i = 0; i < 3; i++)
		{
			glActiveTexture(GL_TEXTURE3 + i);
			shader_->SetUniform("cascades[" + std::to_string(i) + "]", 3 + i);
			glBindTexture(GL_TEXTURE_2D, buffers_.at("DepthBuffer" + std::to_string(i))->getAttachmentHandle(0));
		}

		glm::vec3 direction = glm::normalize(dirLight->getDirection());
		shader_->SetUniform("light.dir", glm::vec3(view * glm::vec4(direction, 0.0f)));
		shader_->SetUniform("light.color", dirLight->getColor());

		glm::mat4 lightView = dirLight->computeLighView();
		for(int i = 0; i < 3; i++)
		{
			shader_->SetUniform("lightMat[" + std::to_string(i) + "]", dirLight->getOrthogonalMtx(i) * lightView);
			shader_->SetUniform("depth[" + std::to_string(i) + "]", dirLight->getSplitPlane(i));
		}

		shader_->SetUniform("viewPos", glm::vec3(glm::inverse(view)[3]));
		shader_->SetUniform("viewMat", view);
		shader_->SetUniform("bias", 0.001f);
		shader_->SetUniform("pcf", 0);
		shader_->SetUniform("blendArea", dirLight->getBlendArea());
		shader_->SetUniform("colorsBool", false);

		renderQuad();

		glDisable(GL_BLEND);
		glDepthMask(GL_TRUE);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glBindVertexArray(0);
		glActiveTexture(GL_TEXTURE0);
		glUseProgram(0);
	}

	ShadowMapDrawPass::ShadowMapDrawPass( KRenderer* renderer, KShader* shader ) : KPass::KPass(renderer, shader)    
	{
		LOG_TRACE("Shadow Map Draw Pass was succesfully created");
	}

	// this is a debug pass to visualize the shadow maps
	void ShadowMapDrawPass::execute(const glm::mat4& view, const glm::mat4& viewProj) const	
	{
		
		auto dirLight = owner_->getDirLight();

		if(dirLight == nullptr)
			return;

		// Enable blending
		glDisable(GL_BLEND);

		shader_->Use();

		for (int i = 0; i < 3; i++)
		{
			glm::mat4 m2w = glm::translate(glm::mat4(1), glm::vec3(-0.85 + i * 0.3, -0.3, 0)) * glm::scale(glm::mat4(1), glm::vec3(1 / 8.f, 1/8.f * 16/9.f, 0));

			shader_->SetUniform("m2w", m2w);

			//activate the textures of the semifinalImage
			glActiveTexture(GL_TEXTURE0);
			shader_->SetUniform("depthMap", 0);
			glBindTexture(GL_TEXTURE_2D, buffers_.at("DepthBuffer" + std::to_string(i))->getAttachmentHandle(0));

			renderQuad();
		}

		//go back to default
		glActiveTexture(GL_TEXTURE0);
		glBindVertexArray(0);
		glUseProgram(0);
	}
    void KPass::blitBuffers(const unsigned int src, const unsigned int dst, bool copy) const
	{
		glBindFramebuffer(GL_FRAMEBUFFER, dst);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		if (copy)
		{
			// copy contents
			glBindFramebuffer(GL_READ_FRAMEBUFFER, src);
			glBindFramebuffer(GL_DRAW_FRAMEBUFFER, dst); // write to default framebuffer
			
			//TODO : change this so that is not fixed
		    glBlitFramebuffer(0, 0, 1600, 900, 0, 0, 1600, 900, GL_DEPTH_BUFFER_BIT, GL_NEAREST); 
		}

		glBindFramebuffer(GL_FRAMEBUFFER, dst);
	}

    void KPass::bindFrameBuffer(GLuint buffer, bool clear) const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, buffer);
		if(clear)
		{
			glClearColor(0.0, 0.0, 0.0, 1.0); // keep it black so it doesn't leak 
	    	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		}
    }

    void KPass::attachBuffer(const std::string& key, KBuffer* buffer)
	{
		if(buffers_.find(key) != buffers_.end())
			return;

		buffers_.insert_or_assign(key, buffer);
	}


    const std::vector<std::unique_ptr<KMesh>>& KPass::getMeshes() const
    {
        return owner_->getMeshes();
    }

    const std::vector<std::unique_ptr<KLight>>& KPass::getLights() const
    {
        return owner_->getLights();
    }

    unsigned KPass::getShaderID() const
	{
		return shader_->ID;
	}

    const KBuffer* KPass::getBuffer(const std::string& key) const 
	{
		if(buffers_.find(key) == buffers_.end())
			return nullptr;

		return buffers_.at(key);
	}

	
}