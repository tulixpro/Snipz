// FRANKFURT LIFE - wind deformation for foliage vertex shader.
// Vertex colors: R = stiffness (0 rigid, 1 flexible), G = height mask.
// The renderer must provide world matrices and wind values in the constant buffer.

cbuffer VegetationWind : register(b0)
{
    row_major float4x4 g_worldViewProjection;
    float3 g_windDirection;
    float g_windSpeed;
    float g_worldTime;
    float g_gust;
    float g_turbulence;
    float g_padding;
};

struct VSInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
    float4 color : COLOR0;
};

struct VSOutput
{
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;
    float3 normal : TEXCOORD1;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;
    float heightMask = saturate(input.color.g);
    float flexibility = saturate(input.color.r);
    float phase = g_worldTime * 1.7 + input.position.x * 0.13 + input.position.z * 0.17;
    float sway = sin(phase) * 0.035 + sin(phase * 2.13) * 0.012 * g_turbulence;
    float bend = sway * g_windSpeed * g_gust * flexibility * heightMask;

    float3 displaced = input.position +
        normalize(g_windDirection) * bend;

    output.position = mul(float4(displaced, 1.0), g_worldViewProjection);
    output.uv = input.uv;
    output.normal = normalize(input.normal);
    return output;
}
