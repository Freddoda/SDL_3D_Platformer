struct Vertex{
    float pos[3];
    float col[4];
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

void main(){
    //write shader, also change return & args
}