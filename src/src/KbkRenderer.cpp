
#include "KbkRenderer.h"
#include "Log.h"

/**
 * @file    KRenderer.cpp
 * @brief   Renderer basic ckass and overrudes to update the pipelines automatically 
 *
 * @details  Render class that paints
 *          
 *
 * @author  Markel Sevilla
 * @date    2026-09-25
 * @version 1.0
 */

 namespace Graphics
 {

    KDeferredRenderer::KDeferredRenderer(int width, int height) : KRenderer::KRenderer(width, height)
    {
        //positions, normal, diffuse, depth
       // GLAttachmentKey key[4] = { GLAttachmentKey::PositionAtt, GLAttachmentKey::NormalAtt, GLAttachmentKey::DiffuseAtt, GLAttachmentKey::DepthAtt };
       
       
       //TODO : change the string based key system to a enum based key systemX
       
       //DEPTH BUFFER: helper buffer to check z values in shadows  
        GLAttachment att =  Graphics::GLAttachment::Depth;
        KBuffer* depth[3]; 

        //SHADOW PASS: pass that renders the scene from the light point of view to generate a depth map
        auto pass = subscribePass("data/shaders/shadowVertex.vs", "data/shaders/shadowFragment.fs", PassType::ShadowPass);

        // subscribe a descending resolution shadowmap ( cascaded )
        size_t size = 2048;
        for(int i = 0; i < 3; i++)
        {
            depth[i] = subscribeBuffer(size, size, att);
            size /= 2;            
        }
        
        // TODOD: I need to change the way the passes are attached to the buffers

        //subscrine the buffers 
        pass->attachBuffer("DepthBuffer0", depth[0]);
        pass->attachBuffer("DepthBuffer1", depth[1]);
        pass->attachBuffer("DepthBuffer2", depth[2]);
        
        //GEOMETRY BUFFER: main buffer for storing mesh info
        KAttachment att2[4] = {
            KAttachment(Graphics::GLAttachment::ColorHDR, GLTarget::Tex2D, GLAttachmentKey::Position),
            KAttachment(Graphics::GLAttachment::ColorHDR, GLTarget::Tex2D, GLAttachmentKey::Normal),
            KAttachment(Graphics::GLAttachment::ColorLDR, GLTarget::Tex2D, GLAttachmentKey::Diffuse),
            KAttachment(Graphics::GLAttachment::Depth, GLTarget::Tex2D, GLAttachmentKey::Depth)
        };
        auto buffer = subscribeBuffer(width_, height_, att2, 4);
        
        //GEOMETRY SHADER
        pass = subscribePass("data/shaders/geometryVertex.vs", "data/shaders/geometryFragment.fs", PassType::GPass);
        pass->attachBuffer("GBuffer", buffer);

        //PIXEL BUFFER: intermediate buffer used for several computations
        GLAttachment pixelatt[2] = {Graphics::GLAttachment::ColorHDR, Graphics::GLAttachment::Depth };
        auto pixel = subscribeBuffer(width_, height_, pixelatt, 2);    

        //AMBIENT SHADER
        pass = subscribePass("data/shaders/ambientVertex.vs", "data/shaders/ambientFragment.fs", PassType::AmbientPass);
        pass->attachBuffer("GBuffer", buffer);
        pass->attachBuffer("Pixel", pixel);
       
        //DIRECTIONAL LIGHTING SHADER
        pass = subscribePass("data/shaders/dirLightVertex.vs", "data/shaders/dirLightFragment.fs", PassType::DirLightPass);
        pass->attachBuffer("GBuffer", buffer);
        pass->attachBuffer("Pixel", pixel);
        pass->attachBuffer("DepthBuffer0", depth[0]);
        pass->attachBuffer("DepthBuffer1", depth[1]);
        pass->attachBuffer("DepthBuffer2", depth[2]);

        //SHADOW MAP DRAW SHADER
        pass = subscribePass("data/shaders/dirLightVertex.vs", "data/shaders/shadowMapFrag.fs", PassType::ShadowMapDrawPass);
        pass->attachBuffer("GBuffer", buffer);
        pass->attachBuffer("Pixel", pixel);
        pass->attachBuffer("DepthBuffer0", depth[0]); // TODO: intrnal buffers also need to be changed 
        pass->attachBuffer("DepthBuffer1", depth[1]);
        pass->attachBuffer("DepthBuffer2", depth[2]);
        
        //LIGHTING SHADER 
        pass = subscribePass("data/shaders/lightVertex.vs", "data/shaders/lightFragment.fs", PassType::LightingPass);
        pass->attachBuffer("GBuffer", buffer);
        pass->attachBuffer("Pixel", pixel);

        //DISPLAY SHADER
        pass = subscribePass("data/shaders/displayVertex.vs", "data/shaders/displayFragment.fs", PassType::DisplayPass);
        pass->attachBuffer("Pixel", pixel);

        //Culling(avoid seen back faces of the objs)
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK); // to draw second pass draw again front faces
        glFrontFace(GL_CCW);
        
        //  enable test depths
        glDepthMask(GL_TRUE);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
    }

    void KRenderer::generateQuad()
	{
		quadVAO_ = 0;
		quadVBO_ = 0;

		std::vector<float> quadVertices =
		{
			// positions        // texture Coords
			-1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
			-1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
			 1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
			 1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
		};

		// setup plane VAO
		glGenVertexArrays(1, &quadVAO_);
		glGenBuffers(1, &quadVBO_);
		glBindVertexArray(quadVAO_);
		glBindBuffer(GL_ARRAY_BUFFER, quadVBO_);
		glBufferData(GL_ARRAY_BUFFER, sizeof(float) * quadVertices.size(), quadVertices.data(), GL_STATIC_DRAW);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

	}

    void KRenderer::generateNdcCube()
    {
        ndcCube_ =
		{
			{1.f, 1.f, 1.f , 1  },
			{-1.f,  1.f, 1.f , 1},
			{1.f, -1., 1.f , 1  },
			{1.f, 1.f, -1.f, 1  },
            {-1.f, -1.f, 1.f, 1 },
            {1.f,  -1.f, -1.f, 1},
            {-1.f, 1.f, -1.f, 1 },
            {-1.f, -1.f, -1.f, 1}
		};
    }


    KPass* KRenderer::getLastPass() const 
    {
        return passes_.back().get();
    }

    KBuffer* KRenderer::getLastBuffer() const 
    {
        return buffers_.back().get();
    }
    
    KPass* KRenderer::subscribePass(const char* vPath, const char* fPath, PassType type)
    {
        passes_.push_back(KPass::createPass(this, vPath, fPath, type));

        return getLastPass();
    }


    KBuffer* KRenderer::subscribeBuffer(int width, int height)
    {
        buffers_.push_back( std::make_unique<KBuffer>(width, height));

        return getLastBuffer();
    }

    KBuffer* KRenderer::subscribeBuffer(int width, int height, GLAttachment attachment)
    {
        KAttachment att(attachment);

        buffers_.push_back(  std::make_unique<KBuffer>(width, height, att));

        return getLastBuffer();
    }

    KBuffer* KRenderer::subscribeBuffer(int width, int height,  GLAttachment* attachments, int size)
    {
        std::vector<KAttachment> att;

        //initialize the attachments
        for(int i = 0; i < size; i++)
            att.push_back(Graphics::KAttachment(attachments[i]));

        buffers_.push_back(  std::make_unique<KBuffer>(width, height, att));

        return getLastBuffer();

    }

    KBuffer* KRenderer::subscribeBuffer(int width, int height,  std::vector<GLAttachment>& attachments)
    {
        std::vector<KAttachment> att;

        //initialize the attachments
        for(auto& gl: attachments)
            att.push_back(Graphics::KAttachment(gl));

        buffers_.push_back( std::make_unique<KBuffer>(width, height, att));

        return getLastBuffer();

    }


    KBuffer* KRenderer::subscribeBuffer(int width, int height,  KAttachment& attachment)
    {
        buffers_.push_back( std::make_unique<KBuffer>(width, height, attachment));

        return getLastBuffer();
    }

    KBuffer* KRenderer::subscribeBuffer(int width, int height,  KAttachment* attachments, int size)
    {
        buffers_.push_back( std::make_unique<KBuffer>(width, height, attachments, size));

        return getLastBuffer();
    }

    KBuffer* KRenderer::subscribeBuffer(int width, int height, std::vector<KAttachment>& attachments)
    {
        buffers_.push_back( std::make_unique<KBuffer>(width, height, attachments));

        return getLastBuffer();
    }

    const std::vector<std::unique_ptr<KMesh>>& KRenderer::getMeshes() const
    {
        return meshes_;
    }

    void KRenderer::addMatrixToMesh(int index, const glm::mat4& matrix)
    {
        meshes_[index]->addM2W(matrix);
    }

    //TODO: make the renders constant
    void KDeferredRenderer::render(const glm::mat4& view, const glm::mat4& proj)
    {
        //render all the passes from the renderer
        for(int i = 0; i < passes_.size(); i++)
        {
            if(passes_.at(i).get())
            {
                passes_.at(i)->execute(view, proj);
            }
        }
    }

    void KForwardRenderer::render(const glm::mat4& view, const glm::mat4& proj)
    {

    }

    void KInstancedRenderer::render(const glm::mat4& view, const glm::mat4& proj)
    {

    }

    void KRayTraceRenderer::render(const glm::mat4& view, const glm::mat4& proj)
    {

    }

    void KRenderer::addMesh( KMesh* mesh)
    {
        meshes_.push_back(std::unique_ptr<KMesh>(mesh));
    }

    void KRenderer::addLight( KLight* light)
    {
        lights_.push_back(std::unique_ptr<KLight>(light));
    }


    const std::vector<std::unique_ptr<KLight>>& KRenderer::getLights() const
    {
        return lights_;
    }

    const KDirLight* KRenderer::getDirLight() const
    {
        for(auto& light : lights_ )
        {
            if(light->getType() == KLightType::Directional)
                return static_cast<KDirLight*>(light.get());
        }

        return nullptr;
    }

 }