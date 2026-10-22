struct output
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

output main( float4 pos : POSITION, float2 uv : TEXCOORD ) : SV_POSITION
{
    
    output op;
    op.pos = pos;
    op.uv = uv;
    
	return op;
}