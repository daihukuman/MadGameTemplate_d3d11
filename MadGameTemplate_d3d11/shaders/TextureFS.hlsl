Texture2D tex : register(t0);
SamplerState samplerstate : register(s0);

float4 main(float4 pos : SV_POSITION, float2 uv : TEXCOORD) : SV_TARGET
{
    return tex.Sample(samplerstate, uv);
}