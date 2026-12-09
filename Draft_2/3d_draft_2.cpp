#include<SDL3/SDL.h>
#include<SDL3/SDL_main.h>
#include<SDL3_shadercross/SDL_shadercross.h>
#include<chrono>
#include<thread>
#include<vector>
#include<array>
#include<cmath>
#include<iostream>

namespace Pi{
    const double pi = 3.14159265359;
}

struct Vertex {
    float pos[3];
    float col[4];
};

struct Vect3d{
    float x;
    float y;
    float z;

    Vect3d  operator-(const Vect3d& v){
        return Vect3d{x-v.x,y-v.y,z-v.z};
    }
};

struct Plane{
    //Ax+By+Cz=D
    float xcoeff;
    float ycoeff;
    float zcoeff;
    float constant;
};

struct Line{
    Vect3d posVect;
    Vect3d dirVect;
};

struct Polygon{
    Plane plane;
    Line side1;
    Line side2;
    Line side3;
    Line normalVect;

    Polygon(Vect3d vert1, Vect3d vert2, Vect3d vert3){
        this->side1.posVect = vert1;
        this->side1.dirVect = vert2-vert1;
        this->side2.posVect = vert2;
        this->side2.dirVect = vert3-vert2;
        this->side3.posVect = vert3;
        this->side3.dirVect = vert1-vert3;

        Vect3d dirVect12 = {vert1.x-vert2.x, vert1.y-vert2.y, vert1.z-vert2.z};
        Vect3d dirVect13 = {vert1.x-vert3.x, vert1.y-vert3.y, vert1.z-vert3.z};;
        Vect3d crossProd;
        crossProd.x = dirVect12.y*dirVect13.z-dirVect12.z*dirVect13.y;
        crossProd.y = dirVect12.z*dirVect13.x-dirVect12.x*dirVect13.z;
        crossProd.z = dirVect12.x*dirVect13.y-dirVect12.y*dirVect13.x;

        this->normalVect.posVect=vert1;
        this->normalVect.dirVect=crossProd;

        this->plane.xcoeff = crossProd.x;
        this->plane.ycoeff = crossProd.y;
        this->plane.zcoeff = crossProd.z;
        this->plane.constant = crossProd.x*vert1.x+crossProd.y*vert1.y+crossProd.z*vert1.z;
    }
};

struct Ray{
    Line rayLine;
    Vect3d collPoint;
    bool coll;
};

class Cube{
    private:
    Vect3d pos;
    Vect3d size;
    std::vector<Polygon> polygons;

    public:

    Cube(std::array<float,3> position, std::array<float,3> dimensions){
        pos.x=position[0]; pos.y=position[1]; pos.z=position[2];
        size.x=dimensions[0]; size.y=dimensions[1]; size.z=dimensions[2];

        //calculate the polygons
    }


    std::vector<Polygon> getPolygons(){
        return polygons;
    }

};

class Objectholder{
    private:
    std::vector<Cube> cubes;
    std::vector<Polygon> cubePolygons;
    std::vector<Polygon> polygons;

    public:
    Objectholder(){}

    void giveCubes(std::vector<Cube> cubes){
        this->cubes = cubes;

        for (Cube &cube : cubes){
            for (Polygon polygon : cube.getPolygons()){
                cubePolygons.push_back(polygon);
            }
        }
    }

    void givePolys(std::vector<Polygon> polys){
        this->polygons = polys;
    }

};

class Camera{
    private:
    float posX; float posY; float posZ;
    float angleA; //up&down ; -80,80
    float angleB; //left&right ; 0,360
    float speed;
    float FOV;

    public:

    Camera(){}
    
    Camera(float posX, float posY, float posZ, float angleA, float angleB){
        this->posX=posX;this->posY=posY;this->posZ=posZ;this->angleA=angleA;this->angleB=angleB;
        speed = 1;
        FOV = 100;
    }

    void update(const bool *keys, float mouseX, float mouseY, int windSize){
        angleA-=(mouseY-windSize/2)/4;
        if (angleA<(-80.1)){
            angleA=-80;
        } else if (angleA>80){
            angleA=80;
        }
        angleB+=(mouseX-windSize/2)/4;
        if (angleB<0){
            angleB+=360;
        } else if (angleB>360){
            angleB-=360;
        }

        if (keys[SDL_SCANCODE_W]){
            posZ+= speed*std::sin(Pi::pi*(angleA/180.f));
            posX+= speed*std::cos(Pi::pi*(angleA/180.f))*std::cos(Pi::pi*(angleB/180.f));
            posY+= speed*std::cos(Pi::pi*(angleA/180.f))*std::sin(Pi::pi*(angleB/180.f));
        }
        if (keys[SDL_SCANCODE_S]){
            posZ-= speed*std::sin(Pi::pi*(angleA/180.f));
            posX-= speed*std::cos(Pi::pi*(angleA/180.f))*std::cos(Pi::pi*(angleB/180.f));
            posY-= speed*std::cos(Pi::pi*(angleA/180.f))*std::sin(Pi::pi*(angleB/180.f));
        }
        //add more movement options
    }

    void render(SDL_Window* window, SDL_GPUCommandBuffer* commBuffer, Objectholder &objectHolder, int wSize){

        SDL_GPUTexture* texture; //do not free, belongs to the SDL runtime due to the next function used on it
        SDL_WaitAndAcquireGPUSwapchainTexture(commBuffer, window, &texture, NULL, NULL);

        SDL_GPUColorTargetInfo colTarg = {0};
        if (texture!=nullptr){
            colTarg.texture = texture;
            colTarg.cycle = true;
            colTarg.load_op = SDL_GPU_LOADOP_CLEAR;
            colTarg.store_op = SDL_GPU_STOREOP_STORE;
            colTarg.clear_color = {0.8f, 0.1f, 0.6f, 1.0f};
        };

        SDL_GPURenderPass* renderPass;
        renderPass = SDL_BeginGPURenderPass(commBuffer, &colTarg, 1, NULL);
        SDL_EndGPURenderPass(renderPass);
    }
};

class Program{
    private:
    int wSize;
    Camera camera;
    Objectholder objectHolder;
    SDL_GPUGraphicsPipeline* pipeline; 

    SDL_GPUShader* createShader(SDL_GPUDevice* gpu, std::string hlslSource, SDL_ShaderCross_ShaderStage stage){
        size_t hlslSize = 0;
        void* hlslFile = SDL_LoadFile(hlslSource.c_str(), &hlslSize);
        SDL_ShaderCross_HLSL_Info hlslInfo = {(char*)hlslFile, "main", NULL, NULL, stage, 0};
        size_t spirVsize = 0;
        void* spirVcode = SDL_ShaderCross_CompileSPIRVFromHLSL(&hlslInfo, &spirVsize);

        SDL_ShaderCross_GraphicsShaderMetadata* metadata = SDL_ShaderCross_ReflectGraphicsSPIRV((const Uint8*) spirVcode, spirVsize, 0);

        SDL_ShaderCross_SPIRV_Info spirVinfo = {(const Uint8*) spirVcode, spirVsize, "main", stage, 0};

        SDL_GPUShader* shader = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(gpu, &spirVinfo, &metadata->resource_info, 0);
        if (!shader){
            SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create shader: %s\n", SDL_GetError());
        }

        SDL_free(hlslFile);
        SDL_free(metadata);
        SDL_free(spirVcode);

        return shader;
    }

    public:
    Program(int windowSize){
        wSize=windowSize;
        camera = Camera(0, 0, 0, 0, 0);
        objectHolder = Objectholder();
        objectHolder.givePolys(std::vector<Polygon>{Polygon(Vect3d{0,0,0},Vect3d{0,20,30},Vect3d{40,0,20})});
    }

    void createPipeline(SDL_Window* window, SDL_GPUDevice* gpu, std::string vertSource, std::string fragSource){
        SDL_GPUShader* vertshader = createShader(gpu, vertSource, SDL_SHADERCROSS_SHADERSTAGE_VERTEX);
        SDL_GPUShader* fragshader = createShader(gpu, fragSource, SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT);

        SDL_GPUVertexBufferDescription bufferDesc = {0, sizeof(Vertex), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0};
        SDL_GPUVertexAttribute vertAttr[2] = { {0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(Vertex,pos)}, {1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(Vertex,col)} };
        SDL_GPUColorTargetDescription colTarg = {SDL_GetGPUSwapchainTextureFormat(gpu, window), 
            {SDL_GPU_BLENDFACTOR_SRC_ALPHA,SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,SDL_GPU_BLENDOP_ADD,
            SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_GPU_BLENDOP_ADD,
            SDL_GPU_COLORCOMPONENT_R|SDL_GPU_COLORCOMPONENT_G|SDL_GPU_COLORCOMPONENT_B|SDL_GPU_COLORCOMPONENT_A, true, true} };
        SDL_GPUGraphicsPipelineCreateInfo pipelineInfo = {vertshader, fragshader, {&bufferDesc, 1, vertAttr, 2}, 
            SDL_GPU_PRIMITIVETYPE_TRIANGLELIST, {SDL_GPU_FILLMODE_FILL, SDL_GPU_CULLMODE_NONE, SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE},
            {SDL_GPU_SAMPLECOUNT_1}, {.enable_depth_test = false, .enable_depth_write = false},
            {&colTarg, 1, SDL_GPU_TEXTUREFORMAT_INVALID, false}, 0}; //I don't think this has enough args
        pipeline = SDL_CreateGPUGraphicsPipeline(gpu, &pipelineInfo);
        if (!pipeline){
            SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create shader: %s\n", SDL_GetError());
        }

        SDL_ReleaseGPUShader(gpu, vertshader);
        SDL_ReleaseGPUShader(gpu, fragshader);
    }

    void destroyPipeline(SDL_GPUDevice* gpu){
        SDL_ReleaseGPUGraphicsPipeline(gpu, pipeline);
    }

    void update(const bool *keys, float mouseX, float mouseY, Uint32 mButtons, SDL_Window* window){
        camera.update(keys, mouseX, mouseY, wSize);
        SDL_WarpMouseInWindow(window,static_cast<float>(wSize)/2,static_cast<float>(wSize)/2);

    }

    void draw(SDL_GPUDevice* gpu, SDL_Window* window){
        SDL_GPUCommandBuffer* commBuffer = SDL_AcquireGPUCommandBuffer(gpu);

        camera.render(window, commBuffer, objectHolder, wSize);

        SDL_GPUFence* fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commBuffer);
        SDL_WaitForGPUFences(gpu, true, &fence, 1);
        SDL_ReleaseGPUFence(gpu, fence);
        return;
    }
};


int main(int argc, char* argv[]){
    SDL_GPUDevice* gpu;
    SDL_Window* window;
    
    bool done = false;
    SDL_Init(SDL_INIT_VIDEO);
    SDL_ShaderCross_Init();

    const bool *keys = SDL_GetKeyboardState(NULL);
    float mouseX;
    float mouseY;
    Uint32 mButtons;

    std::chrono::nanoseconds start;
    std::chrono::nanoseconds end;
    std::chrono::nanoseconds duration;
    std::chrono::nanoseconds frametime(16666667);

    int windSize = 720;
    Program program = Program(windSize);

    window = SDL_CreateWindow("3D", windSize, windSize, SDL_WINDOW_MOUSE_FOCUS);
    if (window == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return 1;
    }
    gpu = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL | SDL_GPU_SHADERFORMAT_METALLIB, true, NULL);
    if (gpu == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create gpu: %s\n", SDL_GetError());
        return 2;
    }
    SDL_ClaimWindowForGPUDevice(gpu, window);

    program.createPipeline(window, gpu, std::string(SDL_GetBasePath())+"3D_vertshader.hlsl", std::string(SDL_GetBasePath())+"3D_fragshader.hlsl");

    SDL_WarpMouseInWindow(window,static_cast<float>(windSize)/2,static_cast<float>(windSize)/2);

    while (!done) {
        start = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch());

        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT){
                done = true;
            }
        }
        if (keys[SDL_SCANCODE_ESCAPE]){
            done = true;
        }
        mButtons = SDL_GetMouseState(&mouseX, &mouseY);


        program.update(keys, mouseX, mouseY, mButtons, window);
        program.draw(gpu, window);


        end = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch());
        duration = end - start;
        if (frametime>duration){
            std::this_thread::sleep_for(frametime-duration);
        }
    }

    program.destroyPipeline(gpu);

    SDL_DestroyWindow(window);
    SDL_DestroyGPUDevice(gpu);
    SDL_Quit();
    SDL_ShaderCross_Quit();
    return 0;
}