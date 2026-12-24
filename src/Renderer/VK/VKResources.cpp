#include "Renderer/VK/pch.h"
#include "Renderer/VK/VKResources.hpp"

//===========================================================================================================
// DepthStencilCreation
//===========================================================================================================
DepthStencilCreation& DepthStencilCreation::SetDepth(bool write, VkCompareOp comparison_test) {
    DepthWriteEnable = write;
    DepthComparison = comparison_test;
    // Setting depth like this means we want to use the depth test.
    DepthEnable = 1;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// BlendState
//===========================================================================================================
BlendState& BlendState::SetColor(VkBlendFactor source_color, VkBlendFactor destination_color, VkBlendOp color_operation) {
    SourceColor = source_color;
    DestinationColor = destination_color;
    ColorOperation = color_operation;
    BlendEnabled = 1;

    return *this;
}

BlendState& BlendState::SetAlpha(VkBlendFactor source_color, VkBlendFactor destination_color, VkBlendOp color_operation) {
    SourceAlpha = source_color;
    DestinationAlpha = destination_color;
    AlphaOperation = color_operation;
    SeparateBlend = 1;

    return *this;
}

BlendState& BlendState::SetColorWriteMask(ColorWriteEnabled::Mask value) {
    ColorWriteMask = value;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// BlendStateCreation
//===========================================================================================================
BlendStateCreation& BlendStateCreation::Reset() {
    ActiveStates = 0;

    return *this;
}

BlendState& BlendStateCreation::AddBlendState() {
    return BlendStates[ActiveStates++];
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// BufferCreation
//===========================================================================================================
BufferCreation& BufferCreation::Reset() {
    Size = 0;
    InitialData = nullptr;

    return *this;
}

BufferCreation& BufferCreation::Set(VkBufferUsageFlags flags, ResourceUsageType::Enum usage, std::uint32_t size) {
    TypeFlags = flags;
    Usage = usage;
    Size = size;

    return *this;
}

BufferCreation& BufferCreation::SetData(void* data) {
    InitialData = data;

    return *this;
}

BufferCreation& BufferCreation::SetName(const char* name) {
    Name = name;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// TextureCreation
//===========================================================================================================
TextureCreation& TextureCreation::SetSize(std::uint16_t width, std::uint16_t height, std::uint16_t depth) {
    Width = width;
    Height = height;
    Depth = depth;

    return *this;
}

TextureCreation& TextureCreation::SetFlags(std::uint8_t mipmaps, std::uint8_t flags) {
    Mipmaps = mipmaps;
    Flags = flags;

    return *this;
}

TextureCreation& TextureCreation::SetFormatType(VkFormat format, TextureType::Enum type) {
    Format = format;
    Type = type;

    return *this;
}

TextureCreation& TextureCreation::SetName(const char* name) {
    Name = name;

    return *this;
}

TextureCreation& TextureCreation::SetData(void* data) {
    InitialData = data;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// SamplerCreation
//===========================================================================================================
SamplerCreation& SamplerCreation::SetMinMagMip(VkFilter min, VkFilter mag, VkSamplerMipmapMode mip) {
    MinFilter = min;
    MagFilter = mag;
    MipFilter = mip;

    return *this;
}

SamplerCreation& SamplerCreation::SetAddressModeU(VkSamplerAddressMode u) {
    AddressModeU = u;

    return *this;
}

SamplerCreation& SamplerCreation::SetAddressModeUV(VkSamplerAddressMode u, VkSamplerAddressMode v) {
    AddressModeU = u;
    AddressModeV = v;

    return *this;
}

SamplerCreation& SamplerCreation::SetAddressModeUVW(VkSamplerAddressMode u, VkSamplerAddressMode v, VkSamplerAddressMode w) {
    AddressModeU = u;
    AddressModeV = v;
    AddressModeW = w;

    return *this;
}

SamplerCreation& SamplerCreation::SetName(const char* name) {
    Name = name;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// ShaderStateCreation
//===========================================================================================================
ShaderStateCreation& ShaderStateCreation::Reset() {
    StagesCount = 0;

    return *this;
}

ShaderStateCreation& ShaderStateCreation::SetName(const char* name) {
    Name = name;

    return *this;
}

ShaderStateCreation& ShaderStateCreation::AddStage(const char* code, std::uint32_t code_size, VkShaderStageFlagBits type) {
    Stages[StagesCount].Code = code;
    Stages[StagesCount].CodeSize = code_size;
    Stages[StagesCount].Type = type;
    ++StagesCount;

    return *this;
}

ShaderStateCreation& ShaderStateCreation::SetSpvInput(bool value) {
    SpvInput = value;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// DescriptorSetLayoutCreation
//===========================================================================================================
DescriptorSetLayoutCreation& DescriptorSetLayoutCreation::Reset() {
    NumBindings = 0;
    SetIndex = 0;

    return *this;
}

DescriptorSetLayoutCreation& DescriptorSetLayoutCreation::AddBinding(const Binding& binding) {
    Bindings[NumBindings++] = binding;

    return *this;
}

DescriptorSetLayoutCreation& DescriptorSetLayoutCreation::AddBindingAtIndex(const Binding& binding, int index) {
    Bindings[index] = binding;
    NumBindings = (index + 1) > static_cast<std::int64_t>(kMaxDescriptorsPerSet) ? (index + 1) : NumBindings;

    return *this;
}

DescriptorSetLayoutCreation& DescriptorSetLayoutCreation::SetName(const char* name) {
    Name = name;

    return *this;
}

DescriptorSetLayoutCreation& DescriptorSetLayoutCreation::SetSetIndex(std::uint32_t index) {
    SetIndex = index;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// DescriptorSetCreation
//===========================================================================================================
DescriptorSetCreation& DescriptorSetCreation::Reset() {
    NumResources = 0;

    return *this;
}

DescriptorSetCreation& DescriptorSetCreation::SetLayout(DescriptorSetLayoutHandle layout) {
    Layout = layout;

    return *this;
}

DescriptorSetCreation& DescriptorSetCreation::Texture(TextureHandle texture, std::uint16_t binding) {
    // Set a default sampler
    Samplers[NumResources] = kInvalidSampler;
    Bindings[NumResources] = binding;
    Resources[NumResources++] = texture.Index;

    return *this;
}

DescriptorSetCreation& DescriptorSetCreation::Buffer(BufferHandle buffer, std::uint16_t binding) {
    Samplers[NumResources] = kInvalidSampler;
    Bindings[NumResources] = binding;
    Resources[NumResources++] = buffer.Index;

    return *this;
}

DescriptorSetCreation& DescriptorSetCreation::TextureSampler(TextureHandle texture, SamplerHandle sampler, std::uint16_t binding) {
    Bindings[NumResources] = binding;
    Resources[NumResources] = texture.Index;
    Samplers[NumResources++] = sampler;

    return *this;
}

DescriptorSetCreation& DescriptorSetCreation::SetName(const char* name) {
    Name = name;

    return *this;
}
//------------------------------------------------------------------------------------------------




//===========================================================================================================
// VertexInputCreation
//===========================================================================================================
VertexInputCreation& VertexInputCreation::Reset() {
    NumVertexStreams = NumVertexAttributes = 0;

    return *this;
}

VertexInputCreation& VertexInputCreation::AddVertexStream(const VertexStream& stream) {
    VertexStreams[NumVertexStreams++] = stream;

    return *this;
}

VertexInputCreation& VertexInputCreation::AddVertexAttribute(const VertexAttribute& attribute) {
    VertexAttributes[NumVertexAttributes++] = attribute;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// RenderPassOutput
//===========================================================================================================
RenderPassOutput& RenderPassOutput::Reset() {
    NumColorFormats = 0;
    for (std::uint32_t i = 0; i < kMaxImageOutputs; ++i) {
        ColorFormats[i] = VK_FORMAT_UNDEFINED;
    }
    DepthStencilFormat = VK_FORMAT_UNDEFINED;
    ColorOperation = DepthOperation = StencilOperation = RenderPassOperation::DontCare;

    return *this;
}

RenderPassOutput& RenderPassOutput::Color(VkFormat format) {
    ColorFormats[NumColorFormats++] = format;

    return *this;
}

RenderPassOutput& RenderPassOutput::Depth(VkFormat format) {
    DepthStencilFormat = format;

    return *this;
}

RenderPassOutput& RenderPassOutput::SetOperations(RenderPassOperation::Enum color, RenderPassOperation::Enum depth, RenderPassOperation::Enum stencil) {
    ColorOperation = color;
    DepthOperation = depth;
    StencilOperation = stencil;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// RenderPassCreation
//===========================================================================================================
RenderPassCreation& RenderPassCreation::Reset() {
    NumRenderTargets = 0;
    DepthStencilTexture = kInvalidTexture;
    Resize = 0;
    ScaleX = 1.f;
    ScaleY = 1.f;
    ColorOperation = DepthOperation = StencilOperation = RenderPassOperation::DontCare;

    return *this;
}

RenderPassCreation& RenderPassCreation::AddRenderTexture(TextureHandle texture) {
    OutputTextures[NumRenderTargets++] = texture;

    return *this;
}

RenderPassCreation& RenderPassCreation::SetScaling(float scale_x, float scale_y, std::uint8_t resize) {
    ScaleX = scale_x;
    ScaleY = scale_y;
    Resize = resize;

    return *this;
}

RenderPassCreation& RenderPassCreation::SetDepthStencilTexture(TextureHandle texture) {
    DepthStencilTexture = texture;

    return *this;
}

RenderPassCreation& RenderPassCreation::SetName(const char* name) {
    Name = name;

    return *this;
}

RenderPassCreation& RenderPassCreation::SetType(RenderPassType::Enum type) {
    Type = type;

    return *this;
}

RenderPassCreation& RenderPassCreation::SetOperations(RenderPassOperation::Enum color, RenderPassOperation::Enum depth, RenderPassOperation::Enum stencil) {
    ColorOperation = color;
    DepthOperation = depth;
    StencilOperation = stencil;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// PipelineCreation
//===========================================================================================================
PipelineCreation& PipelineCreation::AddDescriptorSetLayout(DescriptorSetLayoutHandle handle) {
    DescriptorSetLayout[NumActiveLayouts++] = handle;

    return *this;
}

RenderPassOutput& PipelineCreation::GetRenderPassOutput() {
    return RenderPass;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// ExecutionBarrier
//===========================================================================================================
ExecutionBarrier& ExecutionBarrier::Reset() {
    NumImageBarriers = NumMemoryBarriers = 0;
    SourcePipelineStage = PipelineStage::DrawIndirect;
    DestinationPipelineStage = PipelineStage::DrawIndirect;

    return *this;
}

ExecutionBarrier& ExecutionBarrier::Set(PipelineStage::Enum source, PipelineStage::Enum destination) {
    SourcePipelineStage = source;
    DestinationPipelineStage = destination;

    return *this;
}

ExecutionBarrier& ExecutionBarrier::AddImageBarrier(const ImageBarrier& image_barrier) {
    ImageBarriers[NumImageBarriers++] = image_barrier;

    return *this;
}

ExecutionBarrier& ExecutionBarrier::AddMemoryBarrier(const struct MemoryBarrier& memory_barrier) {
    MemoryBarriers[NumMemoryBarriers++] = memory_barrier;

    return *this;
}
//-----------------------------------------------------------------------------------------------------------


const char* ToCompilerExtension(VkShaderStageFlagBits value) {
    switch (value) {
    case VK_SHADER_STAGE_VERTEX_BIT     : return "vert";
    case VK_SHADER_STAGE_FRAGMENT_BIT   : return "frag";
    case VK_SHADER_STAGE_COMPUTE_BIT    : return "comp";
    default                             : return "";
    }
}

const char* ToStageDefines(VkShaderStageFlagBits value) {
    switch (value) {
    case VK_SHADER_STAGE_VERTEX_BIT     : return "VERTEX";
    case VK_SHADER_STAGE_FRAGMENT_BIT   : return "FRAGMENT";
    case VK_SHADER_STAGE_COMPUTE_BIT    : return "COMPUTE";
    default                             : return "";
    }
}

VkImageType ToVkImageType(TextureType::Enum type) {
    static VkImageType VK_TARGET[TextureType::Count] = { 
        VK_IMAGE_TYPE_1D, VK_IMAGE_TYPE_2D, VK_IMAGE_TYPE_3D, VK_IMAGE_TYPE_1D, VK_IMAGE_TYPE_2D, VK_IMAGE_TYPE_3D 
    };

    return VK_TARGET[type];
}

VkImageViewType ToVkImageViewType(TextureType::Enum type) {
    static VkImageViewType VK_DATA[] = { 
        VK_IMAGE_VIEW_TYPE_1D, 
        VK_IMAGE_VIEW_TYPE_2D, 
        VK_IMAGE_VIEW_TYPE_3D, 
        VK_IMAGE_VIEW_TYPE_1D_ARRAY, 
        VK_IMAGE_VIEW_TYPE_2D_ARRAY, 
        VK_IMAGE_VIEW_TYPE_CUBE_ARRAY 
    };

    return VK_DATA[type];
}

VkFormat ToVkVertexFormat(VertexComponentFormat::Enum value) {
    // Float, Float2, Float3, Float4, Mat4, Byte, Byte4N, UByte, UByte4N, Short2, Short2N, Short4, Short4N, Uint, Uint2, Uint4, Count
    static VkFormat VK_VETEX_FORMATS[VertexComponentFormat::Count] = { 
        VK_FORMAT_R32_SFLOAT, 
        VK_FORMAT_R32G32_SFLOAT, 
        VK_FORMAT_R32G32B32_SFLOAT, 
        VK_FORMAT_R32G32B32A32_SFLOAT, /*MAT4 TODO*/
        VK_FORMAT_R32G32B32A32_SFLOAT,
        VK_FORMAT_R8_SINT, 
        VK_FORMAT_R8G8B8A8_SNORM, 
        VK_FORMAT_R8_UINT, 
        VK_FORMAT_R8G8B8A8_UINT, 
        VK_FORMAT_R16G16_SINT, 
        VK_FORMAT_R16G16_SNORM,
        VK_FORMAT_R16G16B16A16_SINT, 
        VK_FORMAT_R16G16B16A16_SNORM, 
        VK_FORMAT_R32_UINT, 
        VK_FORMAT_R32G32_UINT, 
        VK_FORMAT_R32G32B32A32_UINT 
    };

    return VK_VETEX_FORMATS[value];
}

VkPipelineStageFlags ToVkPipelineStage(PipelineStage::Enum value) {
    static VkPipelineStageFlags VK_VALUES[] = { 
        VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT, 
        VK_PIPELINE_STAGE_VERTEX_INPUT_BIT, 
        VK_PIPELINE_STAGE_VERTEX_SHADER_BIT, 
        VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, 
        VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, 
        VK_PIPELINE_STAGE_TRANSFER_BIT 
    };

    return VK_VALUES[value];
}

VkAccessFlags UtilToVkAccessFlags(ResourceState state) {
    VkAccessFlags ret = 0;
    if (state & RESOURCE_STATE_COPY_SOURCE) { 
        ret |= VK_ACCESS_TRANSFER_READ_BIT; 
    }
    if (state & RESOURCE_STATE_COPY_DEST) { 
        ret |= VK_ACCESS_TRANSFER_WRITE_BIT;
    }
    if (state & RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER) { 
        ret |= VK_ACCESS_UNIFORM_READ_BIT | VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT;
    }
    if (state & RESOURCE_STATE_INDEX_BUFFER) {
        ret |= VK_ACCESS_INDEX_READ_BIT;
    }
    if (state & RESOURCE_STATE_UNORDERED_ACCESS) {
        ret |= VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT;
    }
    if (state & RESOURCE_STATE_INDIRECT_ARGUMENT) {
        ret |= VK_ACCESS_INDIRECT_COMMAND_READ_BIT;
    }
    if (state & RESOURCE_STATE_RENDER_TARGET) {
        ret |= VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    }
    if (state & RESOURCE_STATE_DEPTH_WRITE) {
        ret |= VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    }
    if (state & RESOURCE_STATE_SHADER_RESOURCE) {
        ret |= VK_ACCESS_SHADER_READ_BIT;
    }
    if (state & RESOURCE_STATE_PRESENT) {
        ret |= VK_ACCESS_MEMORY_READ_BIT;
    }
    if (state & RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE) {
        ret |= VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    }

    return ret;
}

VkImageLayout UtilToVkImageLayout(ResourceState usage) {
    if (usage & RESOURCE_STATE_COPY_SOURCE)
        return VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

    if (usage & RESOURCE_STATE_COPY_DEST)
        return VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;

    if (usage & RESOURCE_STATE_RENDER_TARGET)
        return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    if (usage & RESOURCE_STATE_DEPTH_WRITE)
        return VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    if (usage & RESOURCE_STATE_DEPTH_READ)
        return VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;

    if (usage & RESOURCE_STATE_UNORDERED_ACCESS)
        return VK_IMAGE_LAYOUT_GENERAL;

    if (usage & RESOURCE_STATE_SHADER_RESOURCE)
        return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    if (usage & RESOURCE_STATE_PRESENT)
        return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    if (usage == RESOURCE_STATE_COMMON)
        return VK_IMAGE_LAYOUT_GENERAL;

    if (usage == RESOURCE_STATE_SHADING_RATE_SOURCE)
        return VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR;

    return VK_IMAGE_LAYOUT_UNDEFINED;
}

VkPipelineStageFlags UtilDeterminePipelineStageFlags(VkAccessFlags accessFlags, QueueType::Enum queueType) {
    VkPipelineStageFlags flags = 0;

    switch (queueType) {
    case QueueType::Graphics: {
        if ((accessFlags & (VK_ACCESS_INDEX_READ_BIT | VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT)) != 0)
            flags |= VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;

        if ((accessFlags & (VK_ACCESS_UNIFORM_READ_BIT | VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT)) != 0) {
            flags |= VK_PIPELINE_STAGE_VERTEX_SHADER_BIT;
            flags |= VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
            flags |= VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;

            // TODO(marco): check RT extension is present/enabled
            flags |= VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR;
        }

        if ((accessFlags & VK_ACCESS_INPUT_ATTACHMENT_READ_BIT) != 0)
            flags |= VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;

        if ((accessFlags & (VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR)) != 0)
            flags |= VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;

        if ((accessFlags & (VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)) != 0)
            flags |= VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

        if ((accessFlags & VK_ACCESS_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR) != 0)
            flags = VK_PIPELINE_STAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR;

        if ((accessFlags & (VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT)) != 0)
            flags |= VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;

        break;
    }
    case QueueType::Compute: {
        if ((accessFlags & (VK_ACCESS_INDEX_READ_BIT | VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT)) != 0 
            || (accessFlags & VK_ACCESS_INPUT_ATTACHMENT_READ_BIT) != 0 
            || (accessFlags & (VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)) != 0 
            || (accessFlags & (VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT)) != 0)
            return VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;

        if ((accessFlags & (VK_ACCESS_UNIFORM_READ_BIT | VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT)) != 0)
            flags |= VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;

        break;
    }
    case QueueType::CopyTransfer: 
        return VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    default: 
        break;
    }

    // Compatible with both compute and graphics queues
    if ((accessFlags & VK_ACCESS_INDIRECT_COMMAND_READ_BIT) != 0)
        flags |= VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT;

    if ((accessFlags & (VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT)) != 0)
        flags |= VK_PIPELINE_STAGE_TRANSFER_BIT;

    if ((accessFlags & (VK_ACCESS_HOST_READ_BIT | VK_ACCESS_HOST_WRITE_BIT)) != 0)
        flags |= VK_PIPELINE_STAGE_HOST_BIT;

    if (flags == 0)
        flags = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;

    return flags;
}

void UtilAddImageBarrier(
    VKDevice* const pDevice
    , VkCommandBuffer commandBuffer
    , Texture* const pTexture
    , ResourceState oldState, ResourceState newState
    , std::uint32_t baseMipLevel, std::uint32_t mipCount
    , bool isDepth) {
    //rprint( "Transitioning Texture %s from %s to %s\n", texture->name, ResourceStateName( texture->state ), ResourceStateName( newState ) );
    UtilAddImageBarrier(pDevice, commandBuffer, pTexture->VkImage, oldState, newState, baseMipLevel, mipCount, isDepth);
}

void UtilAddImageBarrier(
    VKDevice* const pDevice
    , VkCommandBuffer commandBuffer
    , VkImage image
    , ResourceState oldState, ResourceState newState
    , std::uint32_t baseMipLevel, std::uint32_t mipCount
    , bool isDepth) {
    VkImageMemoryBarrier barrier{ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    barrier.image = image;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.subresourceRange.aspectMask = isDepth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.baseArrayLayer = 0;
    barrier.subresourceRange.layerCount = 1;
    barrier.subresourceRange.levelCount = mipCount;

    barrier.subresourceRange.baseMipLevel = baseMipLevel;
    barrier.oldLayout = UtilToVkImageLayout(oldState);
    barrier.newLayout = UtilToVkImageLayout(newState);
    barrier.srcAccessMask = UtilToVkAccessFlags(oldState);
    barrier.dstAccessMask = UtilToVkAccessFlags(newState);

    const VkPipelineStageFlags SourceStageMask = UtilDeterminePipelineStageFlags(barrier.srcAccessMask, QueueType::Graphics);
    const VkPipelineStageFlags DestinationStageMask = UtilDeterminePipelineStageFlags(barrier.dstAccessMask, QueueType::Graphics);

    vkCmdPipelineBarrier(commandBuffer, SourceStageMask, DestinationStageMask, 0, 0, nullptr, 0, nullptr, 1, &barrier);
}

void UtilAddImageBarrierExt(
    VKDevice* const pDevice
    , VkCommandBuffer commandBuffer
    , VkImage image
    , ResourceState oldState, ResourceState newState
    , std::uint32_t baseMipLevel, std::uint32_t mipCount, std::uint32_t baseArrayLayer, std::uint32_t arrayLayerCount
    , bool isDepth
    , std::uint32_t sourceFamily, std::uint32_t destinationFamily
    , QueueType::Enum sourceQueueType, QueueType::Enum destinationQueueType) {
    VkImageMemoryBarrier barrier{ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    barrier.image = image;
    barrier.srcQueueFamilyIndex = sourceFamily;
    barrier.dstQueueFamilyIndex = destinationFamily;
    barrier.subresourceRange.aspectMask = isDepth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.baseArrayLayer = baseArrayLayer;
    barrier.subresourceRange.layerCount = arrayLayerCount;
    barrier.subresourceRange.levelCount = mipCount;

    barrier.subresourceRange.baseMipLevel = baseMipLevel;
    barrier.oldLayout = UtilToVkImageLayout(oldState);
    barrier.newLayout = UtilToVkImageLayout(newState);
    barrier.srcAccessMask = UtilToVkAccessFlags(oldState);
    barrier.dstAccessMask = UtilToVkAccessFlags(newState);

    const VkPipelineStageFlags SourceStageMask = UtilDeterminePipelineStageFlags(barrier.srcAccessMask, sourceQueueType);
    const VkPipelineStageFlags DestinationStageMask = UtilDeterminePipelineStageFlags(barrier.dstAccessMask, destinationQueueType);

    vkCmdPipelineBarrier(commandBuffer, SourceStageMask, DestinationStageMask, 0, 0, nullptr, 0, nullptr, 1, &barrier);
}

void UtilAddImageBarrierExt(
    VKDevice* const pDevice
    , VkCommandBuffer commandBuffer
    , Texture* const pTexture
    , ResourceState oldState, ResourceState newState
    , std::uint32_t baseMipLevel, std::uint32_t mipCount, std::uint32_t baseArrayLayer, std::uint32_t arrayLayerCount
    , bool isDepth
    , std::uint32_t sourceFamily, std::uint32_t destinationFamily
    , QueueType::Enum sourceQueueType, QueueType::Enum destinationQueueType) {
    UtilAddImageBarrierExt(
        pDevice, 
        commandBuffer, 
        pTexture->VkImage, 
        oldState, newState, 
        baseMipLevel, mipCount, baseArrayLayer, arrayLayerCount,
        isDepth, 
        sourceFamily, destinationFamily, 
        sourceQueueType, destinationQueueType);
}

void UtilAddBufferBarrier(
    VKDevice* const pDevice
    , VkCommandBuffer commandBuffer
    , VkBuffer buffer
    , ResourceState oldState, ResourceState newState
    , std::uint32_t bufferSize) {
    UtilAddBufferBarrierExt(
        pDevice,
        commandBuffer,
        buffer,
        oldState,
        newState,
        bufferSize,
        VK_QUEUE_FAMILY_IGNORED,
        VK_QUEUE_FAMILY_IGNORED,
        QueueType::Graphics,
        QueueType::Graphics);
}

void UtilAddBufferBarrierExt(
    VKDevice* const pDevice
    , VkCommandBuffer commandBuffer
    , VkBuffer buffer
    , ResourceState oldState, ResourceState newState
    , std::uint32_t bufferSize, std::uint32_t sourceFamily, std::uint32_t destinationFamily
    , QueueType::Enum sourceQueueType, QueueType::Enum destinationQueueType) {
    VkBufferMemoryBarrier barrier{ VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER };
    barrier.buffer = buffer;
    barrier.srcQueueFamilyIndex = sourceFamily;
    barrier.dstQueueFamilyIndex = destinationFamily;
    barrier.offset = 0;
    barrier.size = bufferSize;
    barrier.srcAccessMask = UtilToVkAccessFlags(oldState);
    barrier.dstAccessMask = UtilToVkAccessFlags(newState);

    const VkPipelineStageFlags SourceStageMask = UtilDeterminePipelineStageFlags(barrier.srcAccessMask, sourceQueueType);
    const VkPipelineStageFlags DestinationStageMask = UtilDeterminePipelineStageFlags(barrier.dstAccessMask, destinationQueueType);

    vkCmdPipelineBarrier(commandBuffer, SourceStageMask, DestinationStageMask, 0, 0, nullptr, 1, &barrier, 0, nullptr);
}
