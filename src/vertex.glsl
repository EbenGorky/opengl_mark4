#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;

uniform mat4 ModelMat;
uniform mat4 CamMat;

out vec3 Normal;
out vec3 CurrLoc;
out vec2 Texpos;

void main()
{
	Normal = vec3(ModelMat * vec4(aNormal,1.0f));
	CurrLoc = vec3(ModelMat * vec4(aPos, 1.0));
	Texpos = vec2(aTex);
	gl_Position = CamMat * vec4(CurrLoc,1.0f);
}