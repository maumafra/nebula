R"(
#version 330 core

layout (location = 0) in vec3 aModel;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in float aTexIndex;
layout (location = 4) in float aIsText;
layout (location = 5) in float aRotation;

out vec4 vColor;
out vec2 vTexCoord;
out float vTexIndex;
out float vIsText;
out float vLightCount;
out vec3 vModel;
out vec3 vAmbientLight;
out float vRotation;

uniform mat4 uProjection;
uniform mat4 uView;
uniform float uLightCount;
uniform vec3 uAmbientLight;

void main() {
   gl_Position = uProjection * uView * vec4(aModel, 1.0);
   vColor = aColor;
   vTexCoord = aTexCoord;
   vTexIndex = aTexIndex;
   vIsText = aIsText;
   vLightCount = uLightCount;
   vModel = aModel;
   vAmbientLight = uAmbientLight;
   vRotation = aRotation;
}
)"