#version 330

const float RED = 0.2126;
const float GREEN = 0.7152;
const float BLUE = 0.0722;

const float LINEAR = 0.00003;
const float QUADRATIC = 0.00003;

uniform sampler2D texture0;
uniform vec2 lightPosition;

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

float attenuate(float distance, float linear, float quadratic){
    float attenuation = 1.0 / (1.0 + linear * distance + quadratic * distance * distance);
    return attenuation;
}

void main()
{
    float dist = distance(lightPosition, fragPosition);
    float brightness = attenuate(dist, LINEAR, QUADRATIC);

    vec4 color = texture(texture0, fragTexCoord);

    vec3 luminance = vec3(
        dot(
            color.rgb,
            vec3(RED, GREEN, BLUE)
        )
    );

    finalColor = vec4(color.rgb * brightness, color.a);
}
