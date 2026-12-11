cbuffer PerObject : register(b0) {
    row_major float4x4 worldViewProj;
};

Texture2D diffuseTexture : register(t0);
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
    return diffuseTexture.Sample(linearSampler, input.uv) * input.color;
}