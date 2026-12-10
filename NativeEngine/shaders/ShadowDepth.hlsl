// FRANKFURT LIFE - directional shadow depth pass (HLSL).
// Draw the scene once per cascade into a depth texture array.
// This shader writes depth only; the host renderer must create the depth
// textures, cascade matrices, rasterizer bias and comparison sampler.

cbuffer ShadowPass : register(b0)
{
    row_major float4x4 g_lightViewProjection;
};

struct VSInput
{
    float3 position : POSITION;
};

struct VSOutput
{
    float4 position : SV_Position;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;
    output.position = mul(float4(input.position, 1.0), g_lightViewProjection);
    return output;
}

// Depth-only pass: no pixel shader is required by the pipeline.
