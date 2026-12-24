#pragma once

#include <cstdint>

namespace ColorWriteEnabled {
    enum Enum {
        Red = 0, 
        Green, 
        Blue, 
        Alpha, 
        All, 

        Count
    };

    enum Mask {
        RedMask    = 1 << 0, 
        GreenMask  = 1 << 1, 
        BlueMask   = 1 << 2, 
        AlphaMask  = 1 << 3, 
        AllMask    = RedMask | GreenMask | BlueMask | AlphaMask
    };

    static const char* ValueNames[] = {
        "Red", "Green", "Blue", "Alpha", "All", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace ColorWriteEnabled

namespace CullMode {
    enum Enum {
        None = 0, 
        Front, 
        Back, 

        Count
    };

    enum Mask {
        NoneMask    = 1 << 0, 
        FrontMask   = 1 << 1, 
        BackMask    = 1 << 2, 
        CountMask   = 1 << 3
    };

    static const char* ValueNames[] = {
        "None", "Front", "Back", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace CullMode

namespace DepthWriteMask {
    enum Enum {
        Zero = 0, 
        All, 

        Count
    };

    enum Mask {
        ZeroMask    = 1 << 0, 
        AllMask     = 1 << 1, 
        CountMask   = 1 << 2
    };

    static const char* ValueNames[] = {
        "Zero", "All", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace DepthWriteMask

namespace FillMode {
    enum Enum {
        Wireframe = 0, 
        Solid,
        Point,

        Count
    };

    enum Mask {
        WireframeMask   = 1 << 0, 
        SolidMask       = 1 << 1, 
        PointMask       = 1 << 2, 
        CountMask       = 1 << 3
    };

    static const char* ValueNames[] = {
        "Wireframe", "Solid", "Point", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace FillMode

namespace FrontClockwise {
    enum Enum {
        True = 0, 
        False, 

        Count
    };

    enum Mask {
        TrueMask   = 1 << 0, 
        FalseMask  = 1 << 1, 
        CountMask  = 1 << 2
    };

    static const char* s_value_names[] = {
        "True", "False", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? s_value_names[static_cast<int>(e)] : "unsupported");
    }
} // namespace FrontClockwise

namespace StencilOperation {
    enum Enum {
        Keep = 0, 
        Zero, 
        Replace, 
        IncrSat, 
        DecrSat, 
        Invert, 
        Incr, 
        Decr, 

        Count
    };

    enum Mask {
        KeepMask    = 1 << 0, 
        ZeroMask    = 1 << 1, 
        ReplaceMask = 1 << 2, 
        IncrSatMask = 1 << 3, 
        DecrSatMask = 1 << 4, 
        InvertMask  = 1 << 5, 
        IncrMask    = 1 << 6, 
        DecrMask    = 1 << 7, 
        CountMask   = 1 << 8
    };

    static const char* ValueNames[] = {
        "Keep", "Zero", "Replace", "IncrSat", "DecrSat", "Invert", "Incr", "Decr", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace StencilOperation

namespace TopologyType {
    enum Enum {
        Unknown = 0, 
        Point, 
        Line, 
        Triangle, 
        Patch, 

        Count
    };

    enum Mask {
        UnknownMask    = 1 << 0, 
        PointMask      = 1 << 1, 
        LineMask       = 1 << 2, 
        TriangleMask   = 1 << 3, 
        PatchMask      = 1 << 4, 
        CountMask      = 1 << 5
    };

    static const char* ValueNames[] = {
        "Unknown", "Point", "Line", "Triangle", "Patch", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace TopologyType

namespace ResourceUsageType {
    enum Enum {
        Immutable = 0, 
        Dynamic, 
        Stream, 

        Count
    };

    enum Mask {
        ImmutableMask   = 1 << 0, 
        DynamicMask     = 1 << 1, 
        StreamMask      = 1 << 2, 
        CountMask       = 1 << 3
    };

    static const char* ValueNames[] = {
        "Immutable", "Dynamic", "Stream", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace ResourceUsageType

namespace IndexType {
    enum Enum {
        Uint16 = 0,
        Uint32, 

        Count
    };

    enum Mask {
        Uint16Mask  = 1 << 0, 
        Uint32Mask  = 1 << 1, 
        CountMask   = 1 << 2
    };

    static const char* ValueNames[] = {
        "Uint16", "Uint32", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace IndexType

namespace TextureType {
    enum Enum {
        Texture1D = 0, 
        Texture2D, 
        Texture3D, 
        Texture1DArray, 
        Texture2DArray, 
        TextureCubeArray, 

        Count
    };

    enum Mask {
        Texture1DMask           = 1 << 0, 
        Texture2DMask           = 1 << 1, 
        Texture3DMask           = 1 << 2, 
        Texture1DArrayMask      = 1 << 3, 
        Texture2DArrayMask      = 1 << 4, 
        TextureCubeArrayMask    = 1 << 5, 
        CountMask               = 1 << 6
    };

    static const char* ValueNames[] = {
        "Texture1D", "Texture2D", "Texture3D", "Texture1DArray", "Texture2DArray", "TextureCubeArray", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace TextureType

namespace VertexComponentFormat {
    enum Enum {
        Float = 0, 
        Float2, 
        Float3, 
        Float4, 

        Mat4, 

        Byte, 
        Byte4N, 

        UByte, 
        UByte4N, 

        Short2, 
        Short2N, 
        Short4, 
        Short4N, 

        Uint, 
        Uint2, 
        Uint4, 

        Count
    };

    static const char* s_value_names[] = {
        "Float", "Float2", "Float3", "Float4", "Mat4", "Byte", "Byte4N", "UByte", "UByte4N", "Short2", "Short2N", "Short4", "Short4N", "Uint", "Uint2", "Uint4", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? s_value_names[static_cast<int>(e)] : "unsupported");
    }
} // namespace VertexComponentFormat

namespace VertexInputRate {
    enum Enum {
        PerVertex = 0,
        PerInstance,

        Count
    };

    enum Mask {
        PerVertexMask   = 1 << 0, 
        PerInstanceMask = 1 << 1, 
        CountMask       = 1 << 2
    };

    static const char* ValueNames[] = {
        "PerVertex", "PerInstance", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace VertexInputRate

namespace LogicOperation {
    enum Enum {
        Clear = 0,
        Set,
        Copy,
        CopyInverted,
        Noop,
        Invert,
        And,
        Nand,
        Or,
        Nor,
        Xor,
        Equiv,
        AndReverse,
        AndInverted,
        OrReverse,
        OrInverted,
        
        Count
    };

    enum Mask {
        ClearMask        = 1 << 0,
        SetMask          = 1 << 1,
        CopyMask         = 1 << 2,
        CopyInvertedMask = 1 << 3,
        NoopMask         = 1 << 4,
        InvertMask       = 1 << 5,
        AndMask          = 1 << 6,
        NandMask         = 1 << 7,
        OrMask           = 1 << 8,
        NorMask          = 1 << 9,
        XorMask          = 1 << 10,
        EquivMask        = 1 << 11,
        AndReverseMask   = 1 << 12,
        AndInvertedMask  = 1 << 13,
        OrReverseMask    = 1 << 14,
        OrInvertedMask   = 1 << 15,
        CountMask        = 1 << 16
    };

    static const char* ValueNames[] = {
        "Clear", "Set", "Copy", "CopyInverted", "Noop", "Invert", "And", "Nand", "Or", "Nor", "Xor", "Equiv", "AndReverse", "AndInverted", "OrReverse", "OrInverted", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace LogicOperation

namespace QueueType {
    enum Enum {
        Graphics = 0,
        Compute,
        CopyTransfer,
        
        Count
    };

    enum Mask {
        GraphicsMask     = 1 << 0,
        ComputeMask      = 1 << 1,
        CopyTransferMask = 1 << 2,
        CountMask        = 1 << 3
    };

    static const char* ValueNames[] = {
        "Graphics", "Compute", "CopyTransfer", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace QueueType

namespace CommandType {
    enum Enum {
        BindPipeline = 0,
        BindResourceTable,
        BindVertexBuffer,
        BindIndexBuffer,
        BindResourceSet,
        Draw,
        DrawIndexed,
        DrawInstanced,
        DrawIndexedInstanced,
        Dispatch,
        CopyResource,
        SetScissor,
        SetViewport,
        Clear,
        ClearDepth,
        ClearStencil,
        BeginPass,
        EndPass,
        
        Count
    };

    static const char* ValueNames[] = {
        "BindPipeline", "BindResourceTable", "BindVertexBuffer", "BindIndexBuffer", "BindResourceSet", "Draw", "DrawIndexed", "DrawInstanced", "DrawIndexedInstanced", "Dispatch", "CopyResource", "SetScissor", "SetViewport", "Clear", "ClearDepth", "ClearStencil", "BeginPass", "EndPass", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace CommandType

// Manually typed enums /////////////////////////////////////////////////////////

enum DeviceExtensions {
    DeviceExtensionsDebugCallback = 1 << 0,
};

namespace TextureFlags {
    enum Enum {
        Default = 0,
        RenderTarget,
        Compute,
        
        Count
    };

    enum Mask {
        DefaultMask      = 1 << 0,
        RenderTargetMask = 1 << 1,
        ComputeMask      = 1 << 2
    };

    static const char* ValueNames[] = {
        "Default", "RenderTarget", "Compute", "Count"
    };

    static const char* ToString(Enum e) {
        return (static_cast<std::uint32_t>(e) < Enum::Count ? ValueNames[static_cast<int>(e)] : "unsupported");
    }
} // namespace TextureFlags


namespace PipelineStage {
    enum Enum {
        DrawIndirect = 0,
        VertexInput,
        VertexShader,
        FragmentShader,
        RenderTarget,
        ComputeShader,
        Transfer
    };

    enum Mask {
        DrawIndirectMask   = 1 << 0,
        VertexInputMask    = 1 << 1,
        VertexShaderMask   = 1 << 2,
        FragmentShaderMask = 1 << 3,
        RenderTargetMask   = 1 << 4,
        ComputeShaderMask  = 1 << 5,
        TransferMask       = 1 << 6
    };
} // namespace PipelineStage

namespace RenderPassType {
    enum Enum {
        Geometry = 0,
        Swapchain,
        Compute
    };
} // namespace RenderPassType


namespace ResourceDeletionType {
    enum Enum {
        Buffer = 0,
        Texture,
        Pipeline,
        Sampler,
        DescriptorSetLayout,
        DescriptorSet,
        RenderPass,
        ShaderState,
        
        Count
    };
} // namespace ResourceDeletionType

namespace PresentMode {
    enum Enum {
        Immediate = 0,
        VSync,
        VSyncFast,
        VSyncRelaxed,
        
        Count
    }; // enum Enum
} // namespace PresentMode

namespace RenderPassOperation {
    enum Enum {
        DontCare = 0,
        Load,
        Clear,
        
        Count
    }; // enum Enum
} // namespace RenderPassOperation

// TODO: taken from the Forge
enum ResourceState {
    RESOURCE_STATE_UNDEFINED                            = 0,
    RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER           = 0x1,
    RESOURCE_STATE_INDEX_BUFFER                         = 0x2,
    RESOURCE_STATE_RENDER_TARGET                        = 0x4,
    RESOURCE_STATE_UNORDERED_ACCESS                     = 0x8,
    RESOURCE_STATE_DEPTH_WRITE                          = 0x10,
    RESOURCE_STATE_DEPTH_READ                           = 0x20,
    RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE            = 0x40,
    RESOURCE_STATE_PIXEL_SHADER_RESOURCE                = 0x80,
    RESOURCE_STATE_SHADER_RESOURCE                      = 0x40 | 0x80,
    RESOURCE_STATE_STREAM_OUT                           = 0x100,
    RESOURCE_STATE_INDIRECT_ARGUMENT                    = 0x200,
    RESOURCE_STATE_COPY_DEST                            = 0x400,
    RESOURCE_STATE_COPY_SOURCE                          = 0x800,
    RESOURCE_STATE_GENERIC_READ                         = (((((0x1 | 0x2) | 0x40) | 0x80) | 0x200) | 0x800),
    RESOURCE_STATE_PRESENT                              = 0x1000,
    RESOURCE_STATE_COMMON                               = 0x2000,
    RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE    = 0x4000,
    RESOURCE_STATE_SHADING_RATE_SOURCE                  = 0x8000,
};
