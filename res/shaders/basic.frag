#version 330 core

out vec4 FragColor;

in vec3 crntPos;
in vec3 Normal;
in vec2 texCoord;

uniform sampler2D tex0;
uniform vec4 objectColor;
uniform vec3 viewPos; // Pozycja kamery

// --- Struktury Œwiate³ ---
struct DirLight {
    bool enabled;
    vec3 direction;
    vec3 color;
};

struct PointLight {
    bool enabled;
    vec3 position;
    vec3 color;
    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    bool enabled;
    vec3 position;
    vec3 direction;
    vec3 color;
    float cutOff;
    float outerCutOff;
};

// --- Uniformy ---
uniform DirLight dirLight;
uniform PointLight pointLight;
uniform SpotLight spotLight1;
uniform SpotLight spotLight2;

// --- Funkcje ---
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 diffTex) {
    if(!light.enabled) return vec3(0.0);
    vec3 lightDir = normalize(-light.direction);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular (Blinn-Phong)
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 64.0);
    
    vec3 ambient = 0.1 * light.color * diffTex;
    vec3 diffuse = diff * light.color * diffTex;
    vec3 specular = spec * light.color * vec3(0.3); // hardcoded spec material
    
    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 diffTex) {
    if(!light.enabled) return vec3(0.0);
    vec3 lightDir = normalize(light.position - fragPos);
    
    // Attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 32.0);
    
    vec3 ambient = 0.1 * light.color * diffTex;
    vec3 diffuse = diff * light.color * diffTex;
    vec3 specular = spec * light.color * vec3(0.5);
    
    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 diffTex) {
    if(!light.enabled) return vec3(0.0);
    vec3 lightDir = normalize(light.position - fragPos);

    // Spot intensity
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 32.0);
    
    // Attenuation (prosty spadek liniowy dla spotu w tym przypadku, lub brak)
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * (distance * distance));

    vec3 ambient = 0.1 * light.color * diffTex;
    vec3 diffuse = diff * light.color * diffTex;
    vec3 specular = spec * light.color * vec3(0.5);
    
    return (ambient + diffuse + specular) * intensity * attenuation;
}

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - crntPos);
    vec3 diffTex = texture(tex0, texCoord).rgb * objectColor.rgb; // Tekstura + kolor obiektu

    vec3 result = vec3(0.0);

    // 1. Kierunkowe
    result += CalcDirLight(dirLight, norm, viewDir, diffTex);
    // 2. Punktowe (ruchome)
    result += CalcPointLight(pointLight, norm, crntPos, viewDir, diffTex);
    // 3. Reflektory (Spot)
    result += CalcSpotLight(spotLight1, norm, crntPos, viewDir, diffTex);
    result += CalcSpotLight(spotLight2, norm, crntPos, viewDir, diffTex);

    FragColor = vec4(result, 1.0);
}