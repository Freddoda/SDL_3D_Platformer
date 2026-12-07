struct FragShaderInput{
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

float4 main(FragShaderInput input) : SV_target{
    //write shader, also change return & args
    return input.col;
}