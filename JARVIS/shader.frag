#version 330 core
out vec4 FragColor;
void main() {
    FragColor = vec4(1.0, 1.0, 1.0, 1.0); // white points
}

/*
#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec2 iResolution;
uniform float uFFT[256];
// uniform float radiusBase;
// uniform float feather;
uniform int numBins;

float radiusBase = 100.f;
float feather = 1.f;

vec3 mainColor = vec3(1.0, 0.55, 0.0);

float circle(vec2 uv, vec2 center, float r, float feather)
{
    float dist = distance(uv, center);
    return 1.0 - smoothstep(r - feather, r + feather, dist);
}

void main()
{
    vec2 uv = gl_FragCoord.xy - iResolution / 2.f;

    uv = uv * vec2(iResolution.x / iResolution.y, 1.0);

    vec2 center = vec2(0.5, 0.5);

    vec2 dir = uv - center;
    float angle = atan(dir.y, dir.x);
    if (angle < 0.0) angle += 2.0 * 3.1415926;

    int bin = int(angle / (2.0 * 3.1415926) * float(numBins));
    bin = clamp(bin, 0, numBins - 1);

    float amp = uFFT[bin];
    float radius = radiusBase + amp;

    float mask = circle(uv, center, radius, feather);

    FragColor = vec4(mainColor, mask);
}
*/