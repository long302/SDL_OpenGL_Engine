#include"GlobalFile.h"

unsigned int LoadTexture(const char* filePath)
 {
    SDL_Surface* surface{ IMG_Load(filePath) };
    if (!surface)
    {
        std::cout << "Cannot load: " << filePath << "\n";
        SDL_DestroySurface(surface);
        return 0;
    }
    surface =SDL_ConvertSurface(surface,SDL_PIXELFORMAT_ABGR8888);
    SDL_FlipSurface(surface, SDL_FLIP_VERTICAL);
   
    if (!surface)
    {
        SDL_DestroySurface(surface);
        return 0;
    }
    
    unsigned int texture{};
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->w, surface->h, 0, GL_RGBA,GL_UNSIGNED_BYTE, surface->pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    SDL_DestroySurface(surface); 
    return texture;

}
