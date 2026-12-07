struct VertShaderInput{
    float3 pos : TEXCOORD0;
    float4 col : TEXCOORD1;
};

struct VertShaderOutput{
    float4 pos : SV_Position;
    float4 col : TEXCOORD0;
};

struct Vect3d{
    float x,y,z;
};

struct Plane{
    //Ax+By+Cz=D
    float xcoeff;
    float ycoeff;
    float zcoeff;
    float constant;
};

struct Line{
    Vect3d posVect,dirVect;
};

struct Polygon{
    Plane plane;
    Line side1;
    Line side2;
    Line side3;
    Line normalVect;
};

VertShaderOutput main(VertShaderInput input){
    VertShaderOutput output;
    output.pos = float4(input.pos, 1.0f);
    output.col = float4(input.col);
    //write shader, also change return & args
    return output;
}