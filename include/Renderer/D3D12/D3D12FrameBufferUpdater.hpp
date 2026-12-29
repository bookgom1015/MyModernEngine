#pragma once

#include "Renderer/D3D12/D3D12MaterialData.h"

struct PassCB;
struct LightCB;

struct D3D12RenderItem;

class D3D12FrameResource;

class D3D12FrameBufferUpdater {
public:
    struct UpdateContext {
        D3D12FrameResource* FrameResourcePtr;

        RenderCameraDesc Camera;
        DirectX::BoundingSphere SceneBounds;

        std::span<std::vector<std::unique_ptr<D3D12RenderItem>>> RenderItems;
        std::span<D3D12MaterialData> Materials;

        std::span<LightData> Lights;
        std::span<const Mat4> CurrentBonePalette;
        std::span<const Mat4> PreviousBonePalette;

        UINT FrameIndex;
        UINT Width;
        UINT Height;

        Vec2 JitteredOffset;

        float ShadowMapSize;

        bool DlssEnabled;
    };

public:
    bool Initialize();

    bool Update(const UpdateContext& context);

private:
    bool UpdatePassCB(const UpdateContext& context);
    bool UpdateLightCB(const UpdateContext& context);
    bool UpdateObjectCB(const UpdateContext& context);
    bool UpdateMaterialCB(const UpdateContext& context);
    bool UpdateBoneSB(const UpdateContext& context);

private:
    std::unique_ptr<PassCB> mPassCB;
    std::unique_ptr<LightCB> mLightCB;
};