#version 460 core

out vec4 FragColor;

uniform sampler2D accumTex;
uniform sampler2D revealTex;

void main()
{
    ivec2 coord = ivec2(gl_FragCoord.xy);

    float revealage = texelFetch(revealTex, coord, 0).r;

    if (revealage >= 1.0) {
        discard;
    }

    vec4 accum = texelFetch(accumTex, coord, 0);

    if (isinf(accum.a)) {
        accum.rgb = vec3(accum.r);
    }

    vec3 averageColor = accum.rgb / max(accum.a, 1e-5);

    FragColor = vec4(averageColor, 1.0 - revealage);
}