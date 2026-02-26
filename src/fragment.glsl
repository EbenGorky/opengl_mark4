#version 430 core

in vec3 Normal;
in vec3 CurrLoc;
in vec2 Texpos;
out vec4 FragColor;

uniform sampler2D base_color;
uniform sampler2D matalic_color;
uniform sampler2D normal;
uniform vec3 lightpos;

void main()
{
	vec4 lightColor = vec4(1.0f,1.0f,1.0f,1.0f);
	//vec4 objectColor = vec4(1.0, 0.502, 0.0,1.0f);
	vec4 objectColor = vec4(1.0, 1.0, 1.0,1.0f);
	
	vec3 lightdir = normalize(lightpos - CurrLoc);

	float diffuseStr = max(dot(normalize(Normal), lightdir),0.0f);
	vec4 diffuseColor = lightColor * diffuseStr;

	//FragColor = objectColor;
	FragColor = mix(FragColor, vec4(texture(base_color, Texpos)),0.5f);
	FragColor = mix(FragColor, vec4(texture(matalic_color, Texpos)),0.5f);
	FragColor = mix(FragColor, vec4(texture(normal, Texpos)),0.5f);
	//FragColor *= diffuseColor;
	//FragColor *= 6;
}