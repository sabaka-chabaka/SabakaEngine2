cbuffer PerObject : register(b0) {
    row_major float4x4 worldViewProj;
};

cbuffer PerMaterial : register(b1) {
    uint viewMode;
    uint3 materialPadding;
};

Texture2D diffuseTexture : register(t0);
Texture2D specularTexture : register(t1);
SamplerState linearSampler : register(s0);

struct VSInput {
    float3 position : POSITION;
    float4 color    : COLOR;
    float2 uv       : TEXCOORD;
};

struct VSOutput {
    float4 position : SV_POSITION;
    float4 color    : COLOR;
    float2 uv       : TEXCOORD;
};

VSOutput VSMain(VSInput input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), worldViewProj);
    output.color = input.color;
    output.uv = input.uv;
    return output;
}

float4 PSMain(VSOutput input) : SV_TARGET {
    const float4 diffuse = diffuseTexture.Sample(linearSampler, input.uv) * input.color;
    const float specular = specularTexture.Sample(linearSampler, input.uv).r;

    if (viewMode == 1) {
        return float4(specular, specular, specular, 1.0f);
    }

    if (viewMode == 2) {
        return float4(diffuse.rgb * lerp(0.25f, 1.0f, specular), diffuse.a);
    }

    return diffuse;
}