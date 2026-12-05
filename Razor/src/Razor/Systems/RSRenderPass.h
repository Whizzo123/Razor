#pragma once
#include "System.h"
#include "../Coordinator.h"
#include "../Renderer/IRenderer.h"
#include "../Renderer/Shaders/Shader.h"
#include "../Assets/AssetWrapper.h"
namespace Razor
{
	

	class RSRenderPass : public RenderSystem
	{
		
		public:
			RSRenderPass(Ref<Razor::Scene> Scene, std::shared_ptr<IRenderer> EngineRenderer, std::unordered_map<uint8_t, std::shared_ptr<Shader>>& IDToShaderMap)
				: RenderSystem(Scene)
			{
				SystemRenderStage = RenderStage::RENDER_STAGE_RENDER;
				Renderer = EngineRenderer;
				ShaderMap = IDToShaderMap;
			}
			void Render(RenderPipelineData& data) override;
	private:
		void HandleProperties(ShaderPropertySlot& slot, AssetWrapper<Shader>* shader);

		protected:
			std::shared_ptr<IRenderer> Renderer;
			std::unordered_map<uint8_t, std::shared_ptr<Shader>> ShaderMap;
			std::unordered_map<std::string, std::shared_ptr<Shader>> _mShaderNameMap;
	};
}

