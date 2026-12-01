R"(
#version 330 core
out vec4 FragColor;

#define MAX_LIGHTS 16

struct LightSource {
   vec3 position;
   float radius;
   vec3 color;
   float intensity;
};

in vec4 vColor;
in vec2 vTexCoord;
in float vTexIndex;
in float vIsText;
in float vLightCount;
in vec3 vModel;
in vec3 vAmbientLight;
in float vRotation;

// color textures (texture index [0, 7])
uniform sampler2D uTexture0;
uniform sampler2D uTexture1;
uniform sampler2D uTexture2;
uniform sampler2D uTexture3;
uniform sampler2D uTexture4;
uniform sampler2D uTexture5;
uniform sampler2D uTexture6;
uniform sampler2D uTexture7;

// normal textures (texture index [8, 15])
uniform sampler2D uTexture8;
uniform sampler2D uTexture9;
uniform sampler2D uTexture10;
uniform sampler2D uTexture11;
uniform sampler2D uTexture12;
uniform sampler2D uTexture13;
uniform sampler2D uTexture14;
uniform sampler2D uTexture15;

layout (std140) uniform LightSources {
   LightSource lightSources[MAX_LIGHTS];
};

// TBN -> tangent bitangent normal | tangent space normal mapping
// on our 2D engine, all sprites will rotate on the z-axis, which means
// that the normal (z) will always point to z.
// this means that the only thing that we need to worry, is rotation, which could
// interfere on tanget/bitangent axis.
// so the base TBN is a mat3(1.0) and it needs to be rotated as the rotation of the
// sprite.
mat3 getTBN() {
    if (vRotation == 0) {
        return mat3(1.0);
    }

    float c = cos(vRotation);
    float s = sin(vRotation);

    mat3 rotationMatrix = mat3(
         c, s, 0,
        -s, c, 0,
         0, 0, 1
    );

    return rotationMatrix;
}

vec3 getLightContributions(vec4 texNormal) {
    // shifting from [0, 1] to [-1, 1]
    vec3 normal = texNormal.rgb * 2 - 1;

    normal.y *= -1;

    normal = normalize(getTBN() * normal);

    vec3 lightContributions = vec3(0.0);

    for (int i = 0; i < int(vLightCount); i++) {
        LightSource ls = lightSources[i];

        // difference between the Light's Position and Frag's Position
        vec3 delta = ls.position - vModel;

        // distance between those two positions
        float dist = length(delta);
        // delta normalized (in most sources it is described as "L")
        vec3 normalizedDelta = normalize(vec3(normalize(delta.xy), ls.position.z));

        if (dist <= ls.radius) {
            // test both
            float attenuation = smoothstep(ls.radius, 0, dist);
            //float attenuation = mix(0, 1, clamp((dist - ls.radius) / (0 - ls.radius), 0, 1));

            vec3 lightFromSource = ls.color * ls.intensity * attenuation * max(0, dot(normal, normalizedDelta));
            lightContributions += lightFromSource;
        }
    }

    return clamp(vAmbientLight + lightContributions, 0, 1);
}

void main() {
    vec4 texColor = vec4(1.0);
    vec4 texNormal = vec4(0.5, 0.5, 1.0, 0.0);

    int index = int(vTexIndex);
    if (index == 0) {
        texColor = texture(uTexture0, vTexCoord);
        texNormal = texture(uTexture8, vTexCoord);
    } else if (index == 1) {
        texColor = texture(uTexture1, vTexCoord);
        texNormal = texture(uTexture9, vTexCoord);
    } else if (index == 2) {
        texColor = texture(uTexture2, vTexCoord);
        texNormal = texture(uTexture10, vTexCoord);
    } else if (index == 3) {
        texColor = texture(uTexture3, vTexCoord);
        texNormal = texture(uTexture11, vTexCoord);
    } else if (index == 4) {
        texColor = texture(uTexture4, vTexCoord);
        texNormal = texture(uTexture12, vTexCoord);
    } else if (index == 5) {
        texColor = texture(uTexture5, vTexCoord);
        texNormal = texture(uTexture13, vTexCoord);
    } else if (index == 6) {
        texColor = texture(uTexture6, vTexCoord);
        texNormal = texture(uTexture14, vTexCoord);
    } else if (index == 7) {
        texColor = texture(uTexture7, vTexCoord);
        texNormal = texture(uTexture15, vTexCoord);
    }

    vec3 lightContributions = getLightContributions(texNormal);

    if (vIsText > 0.5) { // text sampling (glyph in red channel)
        vec4 sampled = vec4(1.0, 1.0, 1.0, texColor.r);
        FragColor = vec4(vColor.rgb, vColor.a) * sampled;
    } else { // normal textured sprite
        FragColor = vColor * texColor * vec4(lightContributions, 1.0);
    }
}
)"