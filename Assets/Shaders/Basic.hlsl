cbuffer PerObject : register(b0) {
    row_major float4x4 worldViewProj;
};

struct VSInput {
    float3 position : POSITION;
    float4 color    : COLOR;
};

struct VSOutput {
    float4 position : SV_POSITION;
    float4 color    : COLOR;
};

VSOutput VSMain(VSInput input) {
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), worldViewProj);
    output.color = input.color;
    return output;
}

float4 PSMain(VSOutput input) : SV_TARGET {
    return input.color;
}