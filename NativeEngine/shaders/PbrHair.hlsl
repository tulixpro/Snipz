// FRANKFURT LIFE - simplified strand-oriented hair lighting (HLSL).
// Intended for groom cards/strips with tangent data. It is not a full
// strand simulation or a substitute for authored hair geometry.

cbuffer HairMaterial : register(b0)
{
    float4 g_baseColor;
    float  g_roughness;
    float  g_primaryShift;
    float  g_secondaryShift;
    float  g_specularStrength;
};

cbuffer SceneLighting : register(b1)
{
    float3 g_lightDirection;
    float  g_lightIntensity;
    float3 g_cameraPosition;
    float  g_ambientStrength;
};

struct VSInput
{
    float3 position : POSITION;
    float3 normal   : NORMAL;
    float3 tangent  : TANGENT;
    float2 uv       : TEXCOORD0;
};

struct VSOutput
{
    float4 position : SV_Position;
    float3 worldPos : TEXCOORD0;
    float3 normal   : TEXCOORD1;
    float3 tangent  : TEXCOORD2;
    float2 uv       : TEXCOORD3;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;
    output.position = float4(input.position, 1.0); // replace with scene view-projection in renderer
    output.worldPos = input.position;
    output.normal = normalize(input.normal);
    output.tangent = normalize(input.tangent);
    output.uv = input.uv;
    return output;
}

float StrandSpecular(float3 tangent, float3 halfVector, float roughness, float shift)
{
    float3 shiftedTangent = normalize(tangent + shift * normalize(cross(tangent, float3(0,1,0))));
    float sinTheta = length(cross(shiftedTangent, halfVector));
    float exponent = max(2.0, 2.0 / max(0.025, roughness * roughness) - 2.0);
    return pow(saturate(sinTheta), exponent);
}

float4 PSMain(VSOutput input) : SV_Target
{
    float3 N = normalize(input.normal);
    float3 T = normalize(input.tangent);
    float3 L = normalize(-g_lightDirection);
    float3 V = normalize(g_cameraPosition - input.worldPos);
    float3 H = normalize(L + V);

    float ndotl = saturate(dot(N, L));
    float diffuse = ndotl * g_lightIntensity;
    float primary = StrandSpecular(T, H, g_roughness, g_primaryShift);
    float secondary = StrandSpecular(T, H, min(1.0, g_roughness * 1.7), g_secondaryShift);
    float3 lit = g_baseColor.rgb * (g_ambientStrength + diffuse);
    lit += g_specularStrength * (primary * 0.65 + secondary * 0.35);
    return float4(lit, g_baseColor.a);
}
