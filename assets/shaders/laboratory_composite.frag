#version 120
uniform sampler2D scene;
uniform sampler2D lightMap;
uniform float ambientStrength;
uniform float vignetteStrength;
void main() {
    vec2 uv = gl_TexCoord[0].xy;
    vec4 albedo = texture2D(scene, uv);
    vec3 illumination = texture2D(lightMap, uv).rgb;
    vec3 lit = albedo.rgb * clamp(vec3(ambientStrength) + illumination, 0.0, 1.35);
    vec2 centered = uv * 2.0 - 1.0;
    float vignette = 1.0 - vignetteStrength * smoothstep(0.35, 1.45, dot(centered, centered));
    gl_FragColor = vec4(lit * vignette, albedo.a);
}
