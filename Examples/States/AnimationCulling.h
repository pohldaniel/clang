#pragma once

#include <States/StateMachine.h>

#include <WebGPU/WgpData.h>
#include <WebGPU/WgpBuffer.h>
#include <WebGPU/WgpModel.h>

#include <octree/Octree.h>
#include <animation/AnimatedModel.h>
#include <scene/AnimationNode.h>
#include <entities/AnimatedEntity.h>


#include "Camera.h"
#include "TrackBall.h"

class AnimationCulling : public State {

public:

	AnimationCulling(StateMachine& machine);
	~AnimationCulling();

	void fixedUpdate() override;
	void update() override;
	void render() override;

    void OnDraw(const WGPUCommandEncoder& commandEncoder, const WGPURenderPassDescriptor& renderPassDescriptor);
	void OnPostDraw();

	void OnMouseMotion(const Event::MouseMoveEvent& event) override;
	void OnScroll(const Event::MouseWheelEvent& event) override;
	void OnMouseButtonDown(const Event::MouseButtonEvent& event) override;
	void OnMouseButtonUp(const Event::MouseButtonEvent& event) override;
	void OnKeyDown(const Event::KeyboardEvent& event) override;
	void OnKeyUp(const Event::KeyboardEvent& event) override;
	void OnCleanSate() override;
	void resize(int deltaW, int deltaH) override;

private:

	void renderUi(const WGPURenderPassEncoder& renderPassEncoder);

	bool m_initUi = true;
	bool m_drawUi = true;
	bool m_overview = false;
	bool m_debugTree = true;
	bool m_useOcclusion = true;
	bool m_useCulling = true;

	Camera m_camera;
	Uniforms m_uniforms;

	TrackBall m_trackball;
	AnimatedModel m_model;

	SceneNode* m_scene;
	Octree* m_octree;
	Frustum m_frustum;
	glm::mat4 m_view;
	std::vector<AnimatedEntity*> m_entities;

	WgpBuffer m_uniformBuffer;
	WGPUBindGroup m_bindGroup, m_bindGroupBlue;
	WgpModel m_wgpModel;
	WgpTexture m_wgpTextureBlue;
};