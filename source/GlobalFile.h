#define GLM_ENABLE_EXPERIMENTAL
//Link header 
#include<glad/glad.h>
#include<windows.h>
#include<gl/GL.h>
//glm header
#include <glm/vec3.hpp> 
#include <glm/vec4.hpp> 
#include <glm/mat4x4.hpp> 
#include <glm/gtc/matrix_transform.hpp>		
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/quaternion.hpp>
//SDL header
#include<SDL3/SDL.h>
#include<SDL3_image/SDL_image.h>
//STL header
#include<iostream>
#include<thread>
#include<chrono>
#ifndef GLOBAL_FILE_H
#define GLOBAL_FILE_H

static const char* vertexShaderSource{
	"#version 440 core\n"
	"layout (location = 0) in vec3 aPos;\n"
	"layout (location = 1) in vec3 aNormalVector;\n"
	"layout (location = 2 ) in vec2 aTexCoord;\n"
	"uniform mat4 model;\n"
	"uniform mat4 view;\n"
	"uniform mat4 projection;\n"
	"const int lNums = 1;\n"
	"uniform vec3 lPos[lNums];\n"
	"uniform vec3 lPow[lNums];\n"
	"uniform vec3 cPos;\n"
	"out vec3 normalVector;\n"
	"out vec2 TexCoord;\n"
	"out vec3 OLVector[lNums];\n"
	"out vec3 OCVector;\n"
	"out vec3 Pow[lNums];\n"
	"void main()\n"
	"{\n"
	"gl_Position =projection*view*model*vec4(aPos, 1.0);\n"
	"TexCoord=aTexCoord;\n"
	"mat3 normalMatrix = transpose(inverse(mat3(model)));\n"
	"normalVector = normalMatrix * aNormalVector;\n"
	"vec4 tmpPos=model*(vec4(aPos,1.0));\n"
	"vec3 mPos=vec3(tmpPos.x,tmpPos.y,tmpPos.z);\n"
	"OCVector=cPos-mPos;\n"
	"for(int i=0;i<lNums;i++)\n"
	"{"
	"	OLVector[i]=lPos[i]-mPos;\n"
	"	Pow[i]=lPow[i];\n"
	"}"
	"}\0"
}; 
static const char* fragmentShaderSource{
	"#version 440 core\n"
	"out vec4 fragColor;\n"
	"const int lNums = 1;\n"
	"in vec2 TexCoord;\n"
	"in vec3 normalVector;\n"
	"in vec3 OLVector[lNums];\n"
	"in vec3 Pow[lNums];\n"
	"in vec3 OCVector;\n"
	"uniform vec3 ambColor;\n"
	"uniform float shininess;\n"
	"uniform sampler2D Texture_1;\n"
	"uniform sampler2D Texture_2;\n"
	"void main()\n"
	"{\n"
	"vec3 N=normalize(normalVector);\n"
	"vec3 OC =normalize(OCVector);\n"
	"vec3 OL[lNums];\n"
	"vec3 R;\n"
	"vec3 albedo=vec3(texture(Texture_1,TexCoord).xyz);\n"
	"vec3 albedo1=vec3(texture(Texture_2,TexCoord).xyz);\n"
	"vec3 ambient=ambColor*albedo;\n"
	"vec3 diffuse=vec3(0.0);\n"
	"vec3 specular=vec3(0.0);\n"
	"float value1=0;\n"
	"float value2=0;\n"
	"for(int i=0;i<lNums;i++)\n"
	"{\n"
	"	OL[i]=normalize(OLVector[i]);\n"
	"	value1=max(dot(OL[i],N),0.0f);\n"
	"	R=normalize(reflect(-OL[i],N));\n"
	"	value2=pow(max(dot(R,OC),0.0f),shininess);\n"
	"	diffuse += value1*Pow[i]*albedo;\n" //vec3(texture(Texture_1,TexCoord).xyz)
	"	specular += value2*Pow[i]*(albedo1+1.0*(albedo));\n"
	"}\n"
	"	specular = clamp(specular, 0.0, 1.0);\n"
	"	vec3 lightEffect=(ambient+diffuse+0.5*specular);\n"
	"	fragColor =vec4(lightEffect,1.0);\n"
	"}\0"
};
static const char* lightVertexShaderSource{
	"#version 440 core\n"
	"layout (location = 0) in vec3 lPos;\n"
	"uniform mat4 model;\n"
	"uniform mat4 view;\n"
	"uniform mat4 projection;\n"
	"void main()\n"
	"{\n"
	"	gl_Position =projection*view*model*vec4(lPos.x, lPos.y, lPos.z, 1.0);\n"
	"}\0"
};
static const char* lightFragmentShaderSource{
	"#version 440 core\n"
	"out vec4 FragColor;\n"
	"uniform vec3 lPow;\n"
	"void main()\n"
	"{\n"
	"	FragColor=vec4(lPow.x,lPow.y,lPow.z,1.0);\n"
	"}\0"
};

extern unsigned int LoadTexture(const char* filePath);
#endif // !GLOBAL_FILE_H
