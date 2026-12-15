#ifndef COMMON_HLSLI
#define COMMON_HLSLI

#define NUMBER_OF_LIGHTS_ALLOWED 8 
#define MAX_ANIMATION_BONES 128 
#define USE_LIGHTS
#define USE_NOISE

int GetNumMips(TextureCube cubeTex)
{
	int iWidth = 0;
	int iheight = 0;
	int numMips = 0;
	cubeTex.GetDimensions(0, iWidth, iheight, numMips);
	return numMips;
}

cbuffer FrameBuffer : register(b0)
{
    float2 Resolution;
    float TotalTime;
    float DeltaTime;
}

cbuffer CameraBuffer : register(b1)
{
	float4x4 WorldToCamera;
    float4x4 CameraToWorld;
	float4x4 CameraToProjection;
    float4x4 ProjectionToCamera;
	float NearPlane;
	float FarPlane;
	float Unused0;
	float Unused1;
};

cbuffer LightConstantBufferData : register(b2)
{
	struct PointLightData
	{
		float4 position;
		float4 color;
		float range;
		float radius;
        float2 padding;
    } PointLights[NUMBER_OF_LIGHTS_ALLOWED];

	uint NumberOfLights;
	float DirectionalLightSoftness;
	float Garbage1;
    float Garbage2;

	float4 AmbientLightColor;
	float4 DirectionalLightColor;
    float4x4 DirectionalLightToWorldTransform;
    float4x4 DirectionalWorldToLightTransform;
};

cbuffer ShaderSettingsConstantBuffer : register(b3)
{
	float4 CustomShaderParameters;
	float AlphaTestThreshold;
};

cbuffer ObjectBuffer : register(b4)
{
	float4x4 ObjectToWorld;
}

cbuffer CustomShapeConstantBufferData : register(b4)
{
	float4x4 ModelToWorld;
};

cbuffer BoneBuffer : register(b5)
{
	float4x4 Bones[MAX_ANIMATION_BONES];
};

struct ModelVertexInput
{
	float4 position	    :	POSITION;
	float4 vertexColor0	:	COLOR0;
	float4 vertexColor1	:	COLOR1;
	float4 vertexColor2	:	COLOR2;
	float4 vertexColor3	:	COLOR3;
	float2 texCoord0	:	TEXCOORD0;
	float2 texCoord1	:	TEXCOORD1;
	float2 texCoord2	:	TEXCOORD2;
	float2 texCoord3	:	TEXCOORD3;
	float3 normal		:	NORMAL;
	float3 tangent		:	TANGENT;
	float3 binormal	    :	BINORMAL;
	float4 boneIndices  :   BONES;
	float4 weights      :   WEIGHTS;
};

struct ModelVertexToPixel
{
	float4 position			:	SV_POSITION;
	float4 worldPosition	:	POSITION;
	float4 vertexColor0		:	COLOR0;
	float4 vertexColor1		:	COLOR1;
	float4 vertexColor2		:	COLOR2;
	float4 vertexColor3		:	COLOR3;
	float2 texCoord0		:	TEXCOORD0;
	float2 texCoord1		:	TEXCOORD1;
	float2 texCoord2		:	TEXCOORD2;
	float2 texCoord3		:	TEXCOORD3;
	float3 normal			:	NORMAL;
	float3 tangent			:	TANGENT;
	float3 binormal			:	BINORMAL;
};

struct InstancedPixelInputType
{
	float4 position			:	SV_POSITION;
	float4 worldPosition	:	POSITION;
	float2 tex				:	TEXCOORD0;
	float4 color			:	TEXCOORD2;
	float3 normal			:	NORMAL;
	uint instanceId			:	SV_InstanceID;
};

struct PixelOutput
{
	float4 color		:	SV_TARGET;
};

TextureCube environmentTexture : register(t0);

Texture2D albedoTexture		: register(t1);
Texture2D normalTexture		: register(t2);
Texture2D materialTexture	: register(t3);
Texture2D fxTexture			: register(t4);

Texture2D directionalLightShadowMap : register(t8);

SamplerState defaultSampler : register(s0);

float2x2 ComputeRotation(float aRotation) 
{
	float c = cos(aRotation); 
	float s = sin(aRotation);
	return float2x2(c, -s, s, c);
}

// 1D depth conversions
float ConvertScreenDepthToViewDepth(float screenDepth)
{
	return (NearPlane * FarPlane) / (FarPlane - screenDepth * (FarPlane - NearPlane));
}

float ConvertViewDepthToScreenDepth(float viewDepth)
{
	return (FarPlane / (FarPlane - NearPlane)) * (1.0f - NearPlane / viewDepth);
}

// World <-> View
float3 ConvertWorldPositionToViewPosition(float4 worldPosition)
{
	return mul(WorldToCamera, worldPosition).xyz;
}

float3 ConvertViewPositionToWorldPosition(float4 viewPosition)
{
	return mul(CameraToWorld, viewPosition).xyz;
}

// View <-> Screen
float3 ConvertViewPositionToScreenPosition(float4 viewPosition)
{
	float4 clipPos = mul(CameraToProjection, viewPosition);
	float3 ndc = clipPos.xyz / clipPos.w;
	return float3(0.5f + 0.5f * ndc.x, 0.5f - 0.5f * ndc.y, ndc.z);
}

float3 ConvertScreenPositionToViewPosition(float3 screenPosition)
{
	float4 clipPos = float4(screenPosition.x * 2.0f - 1.0f, 1.0f - screenPosition.y * 2.0f, screenPosition.z, 1.0f);
	float4 viewPos = mul(ProjectionToCamera, clipPos);
	return viewPos.xyz / (abs(viewPos.w) > 1e-6f ? viewPos.w : 1e-6f);
}

float3 ConvertScreenPositionToViewPosition(float2 screenUV, float screenDepth)
{
	return ConvertScreenPositionToViewPosition(float3(screenUV, screenDepth));
}

// World <-> Screen
float3 ConvertWorldPositionToScreenPosition(float4 worldPosition)
{
	return ConvertViewPositionToScreenPosition(float4(ConvertWorldPositionToViewPosition(worldPosition), 1.0f));
}

float3 ConvertScreenPositionToWorldPosition(float3 screenPosition)
{
	return ConvertViewPositionToWorldPosition(float4(ConvertScreenPositionToViewPosition(screenPosition), 1.0f));
}

float3 ConvertScreenPositionToWorldPosition(float2 screenUV, float screenDepth)
{
	return ConvertScreenPositionToWorldPosition(float3(screenUV, screenDepth));
}

// Screen UV helpers
float2 ConvertWorldPositionToScreenUV(float4 worldPosition)
{
	return ConvertWorldPositionToScreenPosition(worldPosition).xy;
}

float2 ConvertViewPositionToScreenUV(float4 viewPosition)
{
	return ConvertViewPositionToScreenPosition(viewPosition).xy;
}

// Backward compatibility aliases
float3 ReconstructViewPosition(float2 uv, float depth) { return ConvertScreenPositionToViewPosition(uv, depth); }
float3 ReconstructWorldPosition(float2 uv, float depth) { return ConvertScreenPositionToWorldPosition(uv, depth); }
float GetLogDepth(float4 worldPosition)                 { return ConvertWorldPositionToScreenPosition(worldPosition).z; }
float LogDepthToLinDepth(float depth)                  { return ConvertScreenDepthToViewDepth(depth); }
float GetLinDepth(float4 worldPosition)                { return ConvertWorldPositionToViewPosition(worldPosition).z; }
float2 GetScreenCoords(float4 worldPosition)           { return ConvertWorldPositionToScreenUV(worldPosition); }

#endif
