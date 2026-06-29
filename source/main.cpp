#include"TestObject.h"
#include"Mouse.h"
SDL_Event event;
const bool* key_board = SDL_GetKeyboardState(NULL);
static unsigned int now_frame{0};
static unsigned int tag_frame{0};
int main(int argc, char* argv[])
{

    if (!SDL_Init(SDL_INIT_VIDEO)) return 0;

    SDL_Window* window{ SDL_CreateWindow("Game",(int)WIDTH,(int)HEIGHT,SDL_WINDOW_OPENGL) };
    if (!window) return 0;
    SDL_GLContext context{ SDL_GL_CreateContext(window) };
    if (!context)
    {
        SDL_DestroyWindow(window);
        SDL_GL_DestroyContext(context);
        SDL_Quit();
        return 0;
    }
    SDL_Renderer* renderer{};

    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);
   
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
//CreateObject here!!!
    
    lights.push_back(std::shared_ptr<Light>(new Light()));
    for (std::shared_ptr<Light>& light : lights)
    {
        light->Set_up_object();
    }

    std::vector<std::shared_ptr<TestObject>> objects;
    for (int i = 0; i < 10; i++)
    {
        objects.push_back(std::shared_ptr<TestObject>(new TestObject()));
    }
    for (std::shared_ptr<TestObject>& object : objects)
    {
        object->Set_up_object();
    }

//End CreateObject!!!

    bool end_game{};
    std::chrono::high_resolution_clock::time_point start;
    std::chrono::high_resolution_clock::time_point end;
    auto dur=end-start;
    while (!end_game)
    {      
        start = std::chrono::high_resolution_clock::now();
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                end_game = true;
            }
            else
            {
               
                
            }
        }

        glViewport(0, 0,(int) WIDTH,(int) HEIGHT);
        glEnable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
       if (mouse.Get_state() & SDL_BUTTON_MASK(SDL_BUTTON_RIGHT))
       {
           camera.ref_angle_x = -(mouse.m_y - mouse.pre_m_y) * 0.1f;//notice: y in SDL is converted =)))
           camera.ref_angle_y = (mouse.m_x - mouse.pre_m_x) * 0.1f;
     
       }
       else
       {
           if (mouse.Get_state() & SDL_BUTTON_MASK(SDL_BUTTON_LEFT))
           {
               objects[0]->Turn_around();
           }
       }
        
        mouse.Update();
        camera.Update();
        if (key_board[SDL_SCANCODE_W]) camera.pos += (0.1f * glm::normalize(camera.target));
        if (key_board[SDL_SCANCODE_S]) camera.pos -= (0.1f * glm::normalize(camera.target));
        if (key_board[SDL_SCANCODE_A]) camera.pos -= (0.1f * glm::normalize(glm::cross(camera.target, camera.up)));
        if (key_board[SDL_SCANCODE_D]) camera.pos += (0.1f * glm::normalize(glm::cross(camera.target, camera.up)));
        if (key_board[SDL_SCANCODE_SPACE]) camera.pos += (0.1f * camera.up);
        if (key_board[SDL_SCANCODE_LSHIFT]) camera.pos -= (0.1f * camera.up);
        if (key_board[SDL_SCANCODE_F]&&(now_frame-tag_frame>10))
        {
            camera.type = !camera.type;
            if (camera.type)
            {
                camera.pos -= 3.0f * camera.target;
            }
            else
            {
                camera.pos += 3.0f * camera.target;
            }

            tag_frame = now_frame;

        }

        for (std::shared_ptr<Light>& light : lights)
        {
            light->In_loop();
        }
        for (std::shared_ptr<TestObject>& object : objects)
        {
            object->In_loop();
        }

        SDL_GL_SwapWindow(window);    
        end = std::chrono::high_resolution_clock::now();
        dur = end-start;
        float time = (float)std::chrono::duration_cast<std::chrono::milliseconds>(dur).count() / 1000.0f;
        int du =(int) ((1.0 / 60.0 - time) * 1000.0);
        if (1.0 / time > 60)
            std::this_thread::sleep_for(std::chrono::milliseconds(du));

        end = std::chrono::high_resolution_clock::now();
        dur = end - start;
        std::cout << (float)std::chrono::duration_cast<std::chrono::milliseconds>(dur).count() / 1000.0 << std::endl;
        now_frame++;
    } 
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
