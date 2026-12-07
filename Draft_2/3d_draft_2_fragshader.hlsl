struct Vertex{
    float3 pos : TEXCOORD0;
    float4 col : TEXCOORD1;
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

void main(Vertex input){
    //write shader, also change return & args
}