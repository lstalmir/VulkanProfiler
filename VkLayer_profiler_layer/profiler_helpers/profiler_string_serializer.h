// Copyright (c) 2019-2025 Lukasz Stalmirski
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#pragma once
#include "profiler_string.h"

#include <vulkan/vulkan.h>

#include "profiler_ext/VkProfilerCustomFlagsEXT.h"

namespace Profiler
{
    class DeviceProfilerFrontend;

    /***********************************************************************************\

    Class:
        DeviceProfilerStringSerializer

    Description:
        Serializes structures into human-readable strings.

    \***********************************************************************************/
    class DeviceProfilerStringSerializer
    {
    public:
        inline static const char* DefaultFlagsSeparator = " | ";

        DeviceProfilerStringSerializer( DeviceProfilerFrontend& );

        String GetName( const struct DeviceProfilerDrawcall& ) const;
        String GetName( const struct DeviceProfilerPipelineData&, bool showEntryPoints ) const;
        String GetName( const struct DeviceProfilerSubpassData& ) const;
        String GetName( const struct DeviceProfilerRenderPassData& ) const;
        String GetName( const struct DeviceProfilerRenderPassBeginData&, bool dynamic ) const;
        String GetName( const struct DeviceProfilerRenderPassEndData&, bool dynamic ) const;
        String GetName( const struct DeviceProfilerCommandBufferData& ) const;

        String GetName( const struct VkObject& object ) const;
        String GetObjectID( const struct VkObject& object ) const;
        String GetObjectTypeName( const VkObjectType objectType ) const;
        String GetShortObjectTypeName( const VkObjectType objectType ) const;

        String GetCommandName( const struct DeviceProfilerDrawcall& ) const;

        String GetPointer( const void* ) const;
        String GetBool( VkBool32 ) const;
        String GetVec4( const float* ) const;
        String GetVersion( uint32_t ) const;

        String GetColorHex( const float* ) const;

        String GetByteSize( VkDeviceSize ) const;

        String GetDeviceTypeName( VkPhysicalDeviceType ) const;

        String GetQueueTypeName( VkQueueFlags ) const;
        String GetQueueFlagNames( VkQueueFlags, const char* separator = DefaultFlagsSeparator ) const;

        String GetShaderName( const struct ProfilerShader& ) const;
        String GetShortShaderName( const struct ProfilerShader& ) const;
        String GetShaderStageName( VkShaderStageFlagBits ) const;
        String GetShortShaderStageName( VkShaderStageFlagBits ) const;
        String GetShaderGroupTypeName( VkRayTracingShaderGroupTypeKHR ) const;
        String GetGeneralShaderGroupTypeName( VkShaderStageFlagBits ) const;

        String GetFormatName( VkFormat ) const;
        String GetIndexTypeName( VkIndexType ) const;
        String GetVertexInputRateName( VkVertexInputRate ) const;
        String GetPrimitiveTopologyName( VkPrimitiveTopology ) const;
        String GetPolygonModeName( VkPolygonMode ) const;
        String GetCullModeName( VkCullModeFlags ) const;
        String GetFrontFaceName( VkFrontFace ) const;
        String GetBlendFactorName( VkBlendFactor ) const;
        String GetBlendOpName( VkBlendOp ) const;
        String GetCompareOpName( VkCompareOp ) const;
        String GetLogicOpName( VkLogicOp ) const;
        String GetColorComponentFlagNames( VkColorComponentFlags ) const;
        String GetDynamicStateName( VkDynamicState ) const;

        String GetMemoryPropertyFlagNames( VkMemoryPropertyFlags, const char* separator = DefaultFlagsSeparator ) const;
        String GetBufferUsageFlagNames( VkBufferUsageFlags, const char* separator = DefaultFlagsSeparator ) const;
        String GetImageUsageFlagNames( VkImageUsageFlags, const char* separator = DefaultFlagsSeparator ) const;

        String GetImageTypeName( VkImageType, VkImageCreateFlags = 0, uint32_t = 1 ) const;
        String GetImageTilingName( VkImageTiling ) const;
        String GetImageAspectFlagNames( VkImageAspectFlags, const char* separator = DefaultFlagsSeparator ) const;

        String GetCopyAccelerationStructureModeName( VkCopyAccelerationStructureModeKHR mode ) const;
        String GetAccelerationStructureTypeName( VkAccelerationStructureTypeKHR type ) const;
        String GetAccelerationStructureTypeFlagNames( VkProfilerAccelerationStructureTypeFlagsEXT flags, const char* separator = DefaultFlagsSeparator ) const;
        String GetBuildAccelerationStructureFlagNames( VkBuildAccelerationStructureFlagsKHR flags, const char* separator = DefaultFlagsSeparator ) const;
        String GetBuildAccelerationStructureModeName( VkBuildAccelerationStructureModeKHR mode ) const;

        String GetCopyMicromapModeName( VkCopyMicromapModeEXT mode ) const;
        String GetMicromapTypeName( VkMicromapTypeEXT type ) const;
        String GetMicromapTypeFlagNames( VkFlags flags, const char* separator = DefaultFlagsSeparator ) const;
        String GetBuildMicromapModeName( VkBuildMicromapModeEXT mode ) const;
        String GetBuildMicromapFlagNames( VkBuildMicromapFlagsEXT flags, const char* separator = DefaultFlagsSeparator ) const;

        String GetGeometryTypeName( VkGeometryTypeKHR ) const;
        String GetGeometryFlagNames( VkGeometryFlagsKHR, const char* separator = DefaultFlagsSeparator ) const;

    private:
        DeviceProfilerFrontend& m_Frontend;
    };
}
