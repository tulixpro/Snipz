#version 330

in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
out vec4 finalColor;

void main()
{
    vec2 uv = fragTexCoord;
    vec3 color = texture(texture0, uv).rgb;

    // Filmic shoulder keeps bright skies readable while preserving midtone contrast.
    color = max(color, vec3(0.0));
    color = (color * (2.51 * color + 0.03)) /
            (color * (2.43 * color + 0.59) + 0.14);

    // Gentle coastal grade: slightly richer color, restrained warm highlights.
    float luminance = dot(color, vec3(0.2126, 0.7152, 0.0722));
    color = mix(vec3(luminance), color, 1.08);
    color.r += smoothstep(0.48, 1.0, luminance) * 0.018;
    color.b -= smoothstep(0.48, 1.0, luminance) * 0.008;

    // Subtle edge falloff; center remains clear for gameplay.
    vec2 centered = uv - vec2(0.5);
    float vignette = 1.0 - 0.12 * dot(centered, centered);
    color *= vignette;

    finalColor = vec4(clamp(color, 0.0, 1.0), 1.0) * fragColor;
}
