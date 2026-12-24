#pragma once

namespace spirv {
    struct ParseResult;
} // namespace spirv

struct Allocator;
class VKDevice;

static const std::uint32_t vkInvalidIndex = 0xffffffff;

typedef std::uint32_t ResourceHandle;

struct BufferHandle {
    ResourceHandle                  Index;
}; // struct BufferHandle

struct TextureHandle {
    ResourceHandle                  Index;
}; // struct TextureHandle

struct ShaderStateHandle {
    ResourceHandle                  Index;
}; // struct ShaderStateHandle

struct SamplerHandle {
    ResourceHandle                  Index;
}; // struct SamplerHandle

struct DescriptorSetLayoutHandle {
    ResourceHandle                  Index;
}; // struct DescriptorSetLayoutHandle

struct DescriptorSetHandle {
    ResourceHandle                  Index;
}; // struct DescriptorSetHandle

struct PipelineHandle {
    ResourceHandle                  Index;
}; // struct PipelineHandle

struct RenderPassHandle {
    ResourceHandle                  Index;
}; // struct RenderPassHandle

// Invalid handles
static BufferHandle                 kInvalidBuffer{ vkInvalidIndex };
static TextureHandle                kInvalidTexture{ vkInvalidIndex };
static ShaderStateHandle            kInvalidShader{ vkInvalidIndex };
static SamplerHandle                kInvalidSampler{ vkInvalidIndex };
static DescriptorSetLayoutHandle    kInvalidLayout{ vkInvalidIndex };
static DescriptorSetHandle          kInvalidSet{ vkInvalidIndex };
static PipelineHandle               kInvalidPipeline{ vkInvalidIndex };
static RenderPassHandle             kInvalidPass{ vkInvalidIndex };



// Consts //////////////////////////////////////////////////////////////////

static const std::uint8_t   kMaxImageOutputs            = 8;    // Maximum number of images/render_targets/fbo attachments usable.
static const std::uint8_t   kMaxDescriptorSetLayouts    = 8;    // Maximum number of layouts in the pipeline.
static const std::uint8_t   kMaxShaderStages            = 5;    // Maximum simultaneous shader stages. Applicable to all different type of pipelines.
static const std::uint8_t   kMaxDescriptorsPerSet       = 16;   // Maximum list elements for both descriptor set layout and descriptor sets.
static const std::uint8_t   kMaxVertexStreams           = 16;
static const std::uint8_t   kMaxVertexAttributes        = 16;

static const std::uint32_t  kSubmitHeaderSentinel       = 0xfefeb7ba;
static const std::uint32_t  kMaxResourceDeletions       = 64;

// Resource creation structs //////////////////////////////////////////////

//
//
struct Rect2D {
    float           X                = 0.f;
    float           Y                = 0.f;
    float           Width            = 0.f;
    float           Height           = 0.f;
}; // struct Rect2D

//
//
struct Rect2DInt {
    std::int16_t    X                 = 0;
    std::int16_t    Y                 = 0;
    std::uint16_t   Width             = 0;
    std::uint16_t   Height            = 0;
}; // struct Rect2D

//
//
struct Viewport {
    Rect2DInt       Rect;
    float           MinDepth         = 0.f;
    float           MaxDepth         = 0.f;
}; // struct Viewport

//
//
struct ViewportState {
    std::uint32_t   NumViewports    = 0;
    std::uint32_t   NumScissors     = 0;

    Viewport*       Viewport        = nullptr;
    Rect2DInt*      Scissors        = nullptr;
}; // struct ViewportState

//
//
struct StencilOperationState {
    VkStencilOp     Fail            = VK_STENCIL_OP_KEEP;
    VkStencilOp     Pass            = VK_STENCIL_OP_KEEP;
    VkStencilOp     DepthFail       = VK_STENCIL_OP_KEEP;
    VkCompareOp     Compare         = VK_COMPARE_OP_ALWAYS;
    std::uint32_t   CompareMask     = 0xff;
    std::uint32_t   WriteMask       = 0xff;
    std::uint32_t   Reference       = 0xff;
}; // struct StencilOperationState

//
//
struct DepthStencilCreation {
    StencilOperationState           Front;
    StencilOperationState           Back;
    VkCompareOp                     DepthComparison     = VK_COMPARE_OP_ALWAYS;

    std::uint8_t                    DepthEnable         : 1;
    std::uint8_t                    DepthWriteEnable    : 1;
    std::uint8_t                    StencilEnable       : 1;
    std::uint8_t                    Pad                 : 5;

    // Default constructor
    DepthStencilCreation() : DepthEnable(0), DepthWriteEnable(0), StencilEnable(0) {}

    DepthStencilCreation& SetDepth(bool write, VkCompareOp comparison_test);
}; // struct DepthStencilCreation

struct BlendState {
    VkBlendFactor                   SourceColor         = VK_BLEND_FACTOR_ONE;
    VkBlendFactor                   DestinationColor    = VK_BLEND_FACTOR_ONE;
    VkBlendOp                       ColorOperation      = VK_BLEND_OP_ADD;

    VkBlendFactor                   SourceAlpha         = VK_BLEND_FACTOR_ONE;
    VkBlendFactor                   DestinationAlpha    = VK_BLEND_FACTOR_ONE;
    VkBlendOp                       AlphaOperation      = VK_BLEND_OP_ADD;

    ColorWriteEnabled::Mask         ColorWriteMask      = ColorWriteEnabled::AllMask;

    std::uint8_t                    BlendEnabled        : 1;
    std::uint8_t                    SeparateBlend       : 1;
    std::uint8_t                    Pad                 : 6;


    BlendState() : BlendEnabled(0), SeparateBlend(0) {}

    BlendState& SetColor(VkBlendFactor source_color, VkBlendFactor destination_color, VkBlendOp color_operation);
    BlendState& SetAlpha(VkBlendFactor source_color, VkBlendFactor destination_color, VkBlendOp color_operation);
    BlendState& SetColorWriteMask(ColorWriteEnabled::Mask value);
}; // struct BlendState

struct BlendStateCreation {
    BlendState                      BlendStates[kMaxImageOutputs];
    std::uint32_t                   ActiveStates = 0;

    BlendStateCreation& Reset();
    BlendState& AddBlendState();
}; // BlendStateCreation

//
//
struct RasterizationCreation {
    VkCullModeFlagBits              CullMode    = VK_CULL_MODE_NONE;
    VkFrontFace                     Front       = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    FillMode::Enum                  Fill        = FillMode::Solid;
}; // struct RasterizationCreation

//
//
struct BufferCreation {
    VkBufferUsageFlags              TypeFlags   = 0;
    ResourceUsageType::Enum         Usage       = ResourceUsageType::Immutable;
    std::uint32_t                   Size        = 0;
    void*                           InitialData = nullptr;

    const char* Name = nullptr;

    BufferCreation& Reset();
    BufferCreation& Set(VkBufferUsageFlags flags, ResourceUsageType::Enum usage, std::uint32_t size);
    BufferCreation& SetData(void* data);
    BufferCreation& SetName(const char* name);
}; // struct BufferCreation

//
//
struct TextureCreation {
    void*                           InitialData = nullptr;
    std::uint16_t                   Width       = 1;
    std::uint16_t                   Height      = 1;
    std::uint16_t                   Depth       = 1;
    std::uint8_t                    Mipmaps     = 1;
    std::uint8_t                    Flags       = 0; // TextureFlags bitmasks

    VkFormat                        Format      = VK_FORMAT_UNDEFINED;
    TextureType::Enum               Type        = TextureType::Texture2D;

    const char* Name = nullptr;

    TextureCreation& SetSize(std::uint16_t width, std::uint16_t height, std::uint16_t depth);
    TextureCreation& SetFlags(std::uint8_t mipmaps, std::uint8_t flags);
    TextureCreation& SetFormatType(VkFormat format, TextureType::Enum type);
    TextureCreation& SetName(const char* name);
    TextureCreation& SetData(void* data);
}; // struct TextureCreation

//
//
struct SamplerCreation {
    VkFilter                        MinFilter       = VK_FILTER_NEAREST;
    VkFilter                        MagFilter       = VK_FILTER_NEAREST;
    VkSamplerMipmapMode             MipFilter       = VK_SAMPLER_MIPMAP_MODE_NEAREST;

    VkSamplerAddressMode            AddressModeU    = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode            AddressModeV    = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode            AddressModeW    = VK_SAMPLER_ADDRESS_MODE_REPEAT;

    const char* Name = nullptr;

    SamplerCreation& SetMinMagMip(VkFilter min, VkFilter mag, VkSamplerMipmapMode mip);
    SamplerCreation& SetAddressModeU(VkSamplerAddressMode u);
    SamplerCreation& SetAddressModeUV(VkSamplerAddressMode u, VkSamplerAddressMode v);
    SamplerCreation& SetAddressModeUVW(VkSamplerAddressMode u, VkSamplerAddressMode v, VkSamplerAddressMode w);
    SamplerCreation& SetName(const char* name);
}; // struct SamplerCreation

//
//
struct ShaderStage {
    const char*                     Code        = nullptr;
    std::uint32_t                   CodeSize    = 0;
    VkShaderStageFlagBits           Type        = VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM;
}; // struct ShaderStage

//
//
struct ShaderStateCreation {
    ShaderStage                     Stages[kMaxShaderStages];

    const char*                     Name        = nullptr;

    std::uint32_t                   StagesCount = 0;
    std::uint32_t                   SpvInput    = 0;

    // Building helpers
    ShaderStateCreation& Reset();
    ShaderStateCreation& SetName(const char* name);
    ShaderStateCreation& AddStage(const char* code, std::uint32_t code_size, VkShaderStageFlagBits type);
    ShaderStateCreation& SetSpvInput(bool value);
}; // struct ShaderStateCreation

//
//
struct DescriptorSetLayoutCreation {
    //
    // A single descriptor binding. It can be relative to one or more resources of the same type.
    //
    struct Binding {

        VkDescriptorType            Type    = VK_DESCRIPTOR_TYPE_MAX_ENUM;
        std::uint16_t               Start   = 0;
        std::uint16_t               Count   = 0;
        const char*                 Name    = nullptr; // Comes from external memory.
    }; // struct Binding

    Binding                         Bindings[kMaxDescriptorsPerSet];
    std::uint32_t                   NumBindings = 0;
    std::uint32_t                   SetIndex    = 0;

    const char*                     Name        = nullptr;

    // Building helpers
    DescriptorSetLayoutCreation& Reset();
    DescriptorSetLayoutCreation& AddBinding(const Binding& binding);
    DescriptorSetLayoutCreation& AddBindingAtIndex(const Binding& binding, int index);
    DescriptorSetLayoutCreation& SetName(const char* name);
    DescriptorSetLayoutCreation& SetSetIndex(std::uint32_t index);
}; // struct DescriptorSetLayoutCreation

//
//
struct DescriptorSetCreation {
    ResourceHandle                  Resources[kMaxDescriptorsPerSet];
    SamplerHandle                   Samplers[kMaxDescriptorsPerSet];
    std::uint16_t                   Bindings[kMaxDescriptorsPerSet];

    DescriptorSetLayoutHandle       Layout;
    std::uint32_t                   NumResources    = 0;

    const char*                     Name            = nullptr;

    // Building helpers
    DescriptorSetCreation& Reset();
    DescriptorSetCreation& SetLayout(DescriptorSetLayoutHandle layout);
    DescriptorSetCreation& Texture(TextureHandle texture, std::uint16_t binding);
    DescriptorSetCreation& Buffer(BufferHandle buffer, std::uint16_t binding);
    DescriptorSetCreation& TextureSampler(TextureHandle texture, SamplerHandle sampler, std::uint16_t binding); // TODO: separate samplers from textures
    DescriptorSetCreation& SetName(const char* name);
}; // struct DescriptorSetCreation

//
//
struct DescriptorSetUpdate {
    DescriptorSetHandle             DescriptorSet;

    std::uint32_t                   FrameIssued = 0;
}; // DescriptorSetUpdate

//
//
struct VertexAttribute {
    std::uint16_t                   Location    = 0;
    std::uint16_t                   Binding     = 0;
    std::uint32_t                   Offset      = 0;
    VertexComponentFormat::Enum     Format      = VertexComponentFormat::Count;
}; // struct VertexAttribute

//
//
struct VertexStream {
    std::uint16_t                   Binding     = 0;
    std::uint16_t                   Stride      = 0;
    VertexInputRate::Enum           InputRate   = VertexInputRate::Count;
}; // struct VertexStream

//
//
struct VertexInputCreation {
    std::uint32_t                   NumVertexStreams = 0;
    std::uint32_t                   NumVertexAttributes = 0;

    VertexStream                    VertexStreams[kMaxVertexStreams];
    VertexAttribute                 VertexAttributes[kMaxVertexAttributes];

    VertexInputCreation& Reset();
    VertexInputCreation& AddVertexStream(const VertexStream& stream);
    VertexInputCreation& AddVertexAttribute(const VertexAttribute& attribute);
}; // struct VertexInputCreation

//
//
struct RenderPassOutput {
    VkFormat                        ColorFormats[kMaxImageOutputs];
    VkFormat                        DepthStencilFormat;
    std::uint32_t                   NumColorFormats;

    RenderPassOperation::Enum       ColorOperation   = RenderPassOperation::DontCare;
    RenderPassOperation::Enum       DepthOperation   = RenderPassOperation::DontCare;
    RenderPassOperation::Enum       StencilOperation = RenderPassOperation::DontCare;

    RenderPassOutput& Reset();
    RenderPassOutput& Color(VkFormat format);
    RenderPassOutput& Depth(VkFormat format);
    RenderPassOutput& SetOperations(RenderPassOperation::Enum color, RenderPassOperation::Enum depth, RenderPassOperation::Enum stencil);
}; // struct RenderPassOutput

//
//
struct RenderPassCreation {
    std::uint16_t                   NumRenderTargets = 0;
    RenderPassType::Enum            Type             = RenderPassType::Geometry;

    TextureHandle                   OutputTextures[kMaxImageOutputs];
    TextureHandle                   DepthStencilTexture;

    float                           ScaleX = 1.f;
    float                           ScaleY = 1.f;
    std::uint8_t                    Resize = 1;

    RenderPassOperation::Enum       ColorOperation   = RenderPassOperation::DontCare;
    RenderPassOperation::Enum       DepthOperation   = RenderPassOperation::DontCare;
    RenderPassOperation::Enum       StencilOperation = RenderPassOperation::DontCare;

    const char*                     Name = nullptr;

    RenderPassCreation& Reset();
    RenderPassCreation& AddRenderTexture(TextureHandle texture);
    RenderPassCreation& SetScaling(float scale_x, float scale_y, std::uint8_t resize);
    RenderPassCreation& SetDepthStencilTexture(TextureHandle texture);
    RenderPassCreation& SetName(const char* name);
    RenderPassCreation& SetType(RenderPassType::Enum type);
    RenderPassCreation& SetOperations(RenderPassOperation::Enum color, RenderPassOperation::Enum depth, RenderPassOperation::Enum stencil);
}; // struct RenderPassCreation

//
//
struct PipelineCreation {
    RasterizationCreation           Rasterization;
    DepthStencilCreation            DepthStencil;
    BlendStateCreation              BlendState;
    VertexInputCreation             VertexInput;
    ShaderStateCreation             Shaders;

    RenderPassOutput                RenderPass;
    DescriptorSetLayoutHandle       DescriptorSetLayout[kMaxDescriptorSetLayouts];
    const ViewportState*            Viewport = nullptr;

    std::uint32_t                   NumActiveLayouts = 0;

    const char*                     Name = nullptr;

    PipelineCreation& AddDescriptorSetLayout(DescriptorSetLayoutHandle handle);
    RenderPassOutput& GetRenderPassOutput();

}; // struct PipelineCreation

// API-agnostic structs /////////////////////////////////////////////////////////

//
// Helper methods for texture formats
//
namespace TextureFormat {
    inline bool IsDepthStencil(VkFormat value) {
        return value == VK_FORMAT_D16_UNORM_S8_UINT || value == VK_FORMAT_D24_UNORM_S8_UINT || value == VK_FORMAT_D32_SFLOAT_S8_UINT;
    }
    inline bool IsDepthOnly(VkFormat value) {
        return value >= VK_FORMAT_D16_UNORM && value < VK_FORMAT_D32_SFLOAT;
    }
    inline bool IsStencilOnly(VkFormat value) {
        return value == VK_FORMAT_S8_UINT;
    }

    inline bool HasDepth(VkFormat value) {
        return (value >= VK_FORMAT_D16_UNORM && value < VK_FORMAT_S8_UINT) || (value >= VK_FORMAT_D16_UNORM_S8_UINT && value <= VK_FORMAT_D32_SFLOAT_S8_UINT);
    }
    inline bool HasStencil(VkFormat value) {
        return value >= VK_FORMAT_S8_UINT && value <= VK_FORMAT_D32_SFLOAT_S8_UINT;
    }
    inline bool HasDepthOrStencil(VkFormat value) {
        return value >= VK_FORMAT_D16_UNORM && value <= VK_FORMAT_D32_SFLOAT_S8_UINT;
    }
} // namespace TextureFormat

struct ResourceData {
    void*                           Data = nullptr;

}; // struct ResourceData

//
//
struct ResourceBinding {
    std::uint16_t                   Type  = 0;    // ResourceType
    std::uint16_t                   Start = 0;
    std::uint16_t                   Count = 0;
    std::uint16_t                   Set   = 0;

    const char*                     Name = nullptr;
}; // struct ResourceBinding


// API-agnostic descriptions ////////////////////////////////////////////////////

//
//
struct ShaderStateDescription {
    void*                           NativeHandle = nullptr;
    const char*                     Name         = nullptr;
}; // struct ShaderStateDescription

//
//
struct BufferDescription {
    void*                           NativeHandle = nullptr;
    const char*                     Name         = nullptr;

    VkBufferUsageFlags              TypeFlags = 0;
    ResourceUsageType::Enum         Usage     = ResourceUsageType::Immutable;
    std::uint32_t                   Size      = 0;
    BufferHandle                    ParentHandle;
}; // struct BufferDescription

//
//
struct TextureDescription {
    void*                           NativeHandle = nullptr;
    const char*                     Name         = nullptr;

    std::uint16_t                   Width         = 1;
    std::uint16_t                   Height        = 1;
    std::uint16_t                   Depth         = 1;
    std::uint8_t                    Mipmaps       = 1;
    std::uint8_t                    RenderTarget  = 0;
    std::uint8_t                    ComputeAccess = 0;

    VkFormat                        Format = VK_FORMAT_UNDEFINED;
    TextureType::Enum               Type   = TextureType::Texture2D;
}; // struct TextureDescription

//
//
struct SamplerDescription {
    const char*                     Name = nullptr;

    VkFilter                        MinFilter = VK_FILTER_NEAREST;
    VkFilter                        MagFilter = VK_FILTER_NEAREST;
    VkSamplerMipmapMode             MipFilter = VK_SAMPLER_MIPMAP_MODE_NEAREST;

    VkSamplerAddressMode            AddressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode            AddressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode            AddressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
}; // struct SamplerDescription

//
//
struct DescriptorSetLayoutDescription {
    ResourceBinding                 Bindings[kMaxDescriptorsPerSet];
    std::uint32_t                   NumActiveBindings = 0;
}; // struct DescriptorSetLayoutDescription

//
//
struct DescriptorSetDescription {
    ResourceData                    Resources[kMaxDescriptorsPerSet];
    std::uint32_t                   NumActiveResources = 0;
}; // struct DescriptorSetDescription

//
//
struct PipelineDescription {
    ShaderStateHandle               Shader;
}; // struct PipelineDescription


// API-agnostic resource modifications //////////////////////////////////////////

struct MapBufferParameters {
    BufferHandle                    Buffer;
    std::uint32_t                   Offset = 0;
    std::uint32_t                   Size   = 0;
}; // struct MapBufferParameters

// Synchronization //////////////////////////////////////////////////////////////

//
//
struct ImageBarrier {
    TextureHandle                   Texture;
}; // struct ImageBarrier

//
//
struct MemoryBarrier {
    BufferHandle                    Buffer;
}; // struct MemoryBarrier

//
//
struct ExecutionBarrier {
    PipelineStage::Enum             SourcePipelineStage;
    PipelineStage::Enum             DestinationPipelineStage;

    std::uint32_t                   NewBarrierExperimental = UINT32_MAX;
    std::uint32_t                   LoadOperation          = 0;

    std::uint32_t                   NumImageBarriers;
    std::uint32_t                   NumMemoryBarriers;

    ImageBarrier                    ImageBarriers[8];
    struct MemoryBarrier            MemoryBarriers[8];

    ExecutionBarrier& Reset();
    ExecutionBarrier& Set(PipelineStage::Enum source, PipelineStage::Enum destination);
    ExecutionBarrier& AddImageBarrier(const ImageBarrier& image_barrier);
    ExecutionBarrier& AddMemoryBarrier(const struct MemoryBarrier& memory_barrier);
}; // struct ExecutionBarrier

//
//
struct ResourceUpdate {
    ResourceDeletionType::Enum      Type;
    ResourceHandle                  Handle;
    std::uint32_t                   CurrentFrame;
}; // struct ResourceUpdate

// Resources /////////////////////////////////////////////////////////////

static const std::uint32_t            kMaxSwapchainImages = 3;

struct DeviceStateVulkan;

//
//
struct Buffer {
    ::VkBuffer                      VkBuffer;
    ::VmaAllocation                 VmaAllocation;
    ::VkDeviceMemory                VkDeviceMemory;
    ::VkDeviceSize                  VkDeviceSize;

    VkBufferUsageFlags              TypeFlags    = 0;
    ResourceUsageType::Enum         Usage        = ResourceUsageType::Immutable;
    std::uint32_t                   Size         = 0;
    std::uint32_t                   GlobalOffset = 0;    // Offset into global constant, if dynamic

    BufferHandle                    Handle;
    BufferHandle                    ParentBuffer;

    const char*                     Name = nullptr;
}; // struct Buffer


//
//
struct Sampler {
    ::VkSampler                     VkSampler;

    VkFilter                        MinFilter = VK_FILTER_NEAREST;
    VkFilter                        MagFilter = VK_FILTER_NEAREST;
    VkSamplerMipmapMode             MipFilter = VK_SAMPLER_MIPMAP_MODE_NEAREST;

    VkSamplerAddressMode            AddressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode            AddressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkSamplerAddressMode            AddressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;

    const char*                     Name = nullptr;
}; // struct Sampler

//
//
struct Texture {
    ::VkImage                       VkImage;
    ::VkImageView                   VkImageView;
    ::VkFormat                      VkFormat;
    ::VkImageLayout                 VkImageLayout;
    ::VmaAllocation                 VmaAllocation;

    std::uint16_t                   Width   = 1;
    std::uint16_t                   Height  = 1;
    std::uint16_t                   Depth   = 1;
    std::uint8_t                    Mipmaps = 1;
    std::uint8_t                    Flags   = 0;

    TextureHandle                   Handle;
    TextureType::Enum               Type = TextureType::Texture2D;

    struct Sampler*                 Sampler = nullptr;

    const char*                     Name = nullptr;
}; // struct Texture

//
//
struct ShaderState {
    VkPipelineShaderStageCreateInfo ShaderStageInfo[kMaxShaderStages];

    const char*                     Name = nullptr;

    std::uint32_t                   ActiveShaders    = 0;
    bool                            GraphicsPipeline = false;

    spirv::ParseResult*             ParseResult;
}; // struct ShaderState

//
//
struct DescriptorBinding {
    VkDescriptorType                Type;
    std::uint16_t                   Start = 0;
    std::uint16_t                   Count = 0;
    std::uint16_t                   Set   = 0;

    const char*                     Name = nullptr;
}; // struct DescriptorBinding

//
//
struct DescriptorSetLayout {
    ::VkDescriptorSetLayout         VkDescriptorSetLayout;

    VkDescriptorSetLayoutBinding*   VkBinding   = nullptr;
    DescriptorBinding*              Bindings    = nullptr;
    std::uint16_t                   NumBindings = 0;
    std::uint16_t                   SetIndex    = 0;

    DescriptorSetLayoutHandle       Handle;
}; // struct DescriptorSetLayout

//
//
struct DescriptorSet {
    ::VkDescriptorSet               VkDescriptorSet;

    ResourceHandle*                 Resources = nullptr;
    SamplerHandle*                  Samplers  = nullptr;
    std::uint16_t*                  Bindings  = nullptr;

    const DescriptorSetLayout*      Layout       = nullptr;
    std::uint32_t                   NumResources = 0;
}; // struct DescriptorSet


//
//
struct Pipeline {
    ::VkPipeline                    VkPipeline;
    ::VkPipelineLayout              VkPipelineLayout;

    VkPipelineBindPoint             VkBindPoint;

    ShaderStateHandle               ShaderState;

    const DescriptorSetLayout*      DescriptorSet[kMaxDescriptorSetLayouts];
    ::DescriptorSetLayoutHandle     DescriptorSetLayoutHandle[kMaxDescriptorSetLayouts];
    std::uint32_t                   NumActiveLayouts = 0;

    DepthStencilCreation            DepthStencil;
    BlendStateCreation              BlendState;
    RasterizationCreation           Rasterization;

    PipelineHandle                  Handle;
    bool                            GraphicsPipeline = true;
}; // struct Pipeline


//
//
struct RenderPass {
    ::VkRenderPass                  VkRenderPass;
    VkFramebuffer                   VkFrameBuffer;

    RenderPassOutput                Output;

    TextureHandle                   OutputTextures[kMaxImageOutputs];
    TextureHandle                   OutputDepth;

    RenderPassType::Enum            Type;

    float                           ScaleX    = 1.f;
    float                           ScaleY    = 1.f;
    std::uint16_t                   Width     = 0;
    std::uint16_t                   Height    = 0;
    std::uint16_t                   DispatchX = 0;
    std::uint16_t                   DispatchY = 0;
    std::uint16_t                   DispatchZ = 0;

    std::uint8_t                    Resize           = 0;
    std::uint8_t                    NumRenderTargets = 0;

    const char*                     Name = nullptr;
}; // struct RenderPass

// Enum translations. Use tables or switches depending on the case. ///////
const char*                 ToCompilerExtension(VkShaderStageFlagBits value);
const char*                 ToStageDefines(VkShaderStageFlagBits value);

VkImageType                 ToVkImageType(TextureType::Enum type);
VkImageViewType             ToVkImageViewType(TextureType::Enum type);

VkFormat                    ToVkVertexFormat(VertexComponentFormat::Enum value);

VkPipelineStageFlags        ToVkPipelineStage(PipelineStage::Enum value);

//
//
VkAccessFlags               UtilToVkAccessFlags(ResourceState state);

VkImageLayout               UtilToVkImageLayout(ResourceState usage);

// Determines pipeline stages involved for given accesses
VkPipelineStageFlags        UtilDeterminePipelineStageFlags(VkAccessFlags accessFlags, QueueType::Enum queueType);

void UtilAddImageBarrier(
    VKDevice* const pDevice, 
    VkCommandBuffer commandBuffer, 
    Texture* const pTexture, 
    ResourceState oldState, ResourceState newState,
    std::uint32_t baseMipLevel, std::uint32_t mipCount, 
    bool isDepth);

void UtilAddImageBarrier(
    VKDevice* const pDevice, 
    VkCommandBuffer commandBuffer, 
    VkImage image, 
    ResourceState oldState, ResourceState newState,
    std::uint32_t baseMipLevel, std::uint32_t mipCount, 
    bool isDepth);

void UtilAddImageBarrierExt(
    VKDevice* const pDevice, 
    VkCommandBuffer commandBuffer, 
    VkImage image, 
    ResourceState oldState, ResourceState newState,
    std::uint32_t baseMipLevel, std::uint32_t mipCount, std::uint32_t baseArrayLayer, std::uint32_t arrayLayerCount, 
    bool isDepth, 
    std::uint32_t sourceFamily, std::uint32_t destinationFamily,
    QueueType::Enum sourceQueueType, QueueType::Enum destinationQueueType);

void UtilAddImageBarrierExt(
    VKDevice* const pDevice,
    VkCommandBuffer commandBuffer, 
    Texture* const pTtexture,
    ResourceState oldState, ResourceState newState,
    std::uint32_t baseMipLevel, std::uint32_t mipCount, std::uint32_t baseArrayLayer, std::uint32_t arrayLayerCount, 
    bool isDepth, 
    std::uint32_t sourceFamily, std::uint32_t destinationFamily,
    QueueType::Enum sourceQueueType, QueueType::Enum destinationQueueType);

void UtilAddBufferBarrier(
    VKDevice* const pDevice, 
    VkCommandBuffer commandBuffer, 
    VkBuffer buffer, 
    ResourceState oldState, ResourceState newState,
    std::uint32_t bufferSize);

void UtilAddBufferBarrierExt(
    VKDevice* const pDevice, 
    VkCommandBuffer commandBuffer, 
    VkBuffer buffer, 
    ResourceState oldState, ResourceState newState,
    std::uint32_t bufferSize, std::uint32_t sourceFamily, std::uint32_t destinationFamily,
    QueueType::Enum sourceQueueType, QueueType::Enum destinationQueueType);
